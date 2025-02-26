#include "someip_validator.h"

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
someip_map_handler m_someip_map_handler;

namespace testing
{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeIpValidatorTest
///     :id: TS_UT_SomeIpValidator
///     :tags: test_interface
///         .. doxygengroup:: SomeIpValidator_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class SomeIpValidatorTest : public ::testing::Test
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
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for empty msg_vec
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageEmptyMessage)
{
    ara::core::Vector<uint8_t> msg_vec{};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for message with invalid length
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageInvalidMessageLength)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_UNKNOWN_SERVICE for invalid Service ID
///
/// Expected:
/// - return_code is equal to e_return_code::E_UNKNOWN_SERVICE
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageUnknownServiceID)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x62, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_UNKNOWN_SERVICE, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_UNKNOWN_METHOD for invalid Method ID
///
/// Expected:
/// - return_code is equal to e_return_code::E_UNKNOWN_METHOD
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageUnknownMethodID)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x11, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_UNKNOWN_METHOD, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_UNKNOWN_METHOD for unknown someip Event ID
///
/// Expected:
/// - return_code is equal to e_return_code::E_UNKNOWN_METHOD
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageUnknownEventID)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x03, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_UNKNOWN_METHOD, ret);
}

/// @addtogroup SomeIpValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeIpValidatorTest
///     :id: TS_UT_SomeIpValidator_ValidateSomeipMessageRouteNotFoundWrongSrcAddress
///     :status: accepted
///     :tags: test_interface, test_equi_class
///
///     **Test Case:**
///
///     Tests that checks if validate_someip_message returns e_return_code::E_WRONG_SRC_ADDRESS if tx route not found.
///
///     **Expected Result:**
///
///     - return_code is equal to e_return_code::E_WRONG_SRC_ADDRESS
///
/// @endverbatim
///

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_SRC_ADDRESS if tx route not found.
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_SRC_ADDRESS
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageRouteNotFoundWrongSrcAddress)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};
    // This causes someip_map_handler::get_tx_request_route stub to return nullptr.
    instance_id_t instance_id{0x1337};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint_different_addr = std::make_pair("133.133.133.133", 0x8157);
    ip_endpoint_t dst_endpoint                = std::make_pair("133.133.133.134", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint_different_addr,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);
    EXPECT_EQ(e_return_code::E_WRONG_SRC_ADDRESS, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_SRC_ADDRESS for unknown src address
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_SRC_ADDRESS
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageWrongSrcAddress)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint_different_addr = std::make_pair("192.168.1.30", 0x8157);
    ip_endpoint_t dst_endpoint                = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint_different_addr,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_SRC_ADDRESS, ret);

    ip_endpoint_t src_endpoint_different_port = std::make_pair("192.168.1.20", 0x8156);

    ret = someip_validator::validate_someip_message(msg_vec,
                                                    false,
                                                    src_endpoint_different_port,
                                                    dst_endpoint,
                                                    instance_id,
                                                    major,
                                                    is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_SRC_ADDRESS, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for correct static configuration
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageStaticConfig)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0033};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_SRC_ADDRESS for unknown src
/// address in static configuration
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_SRC_ADDRESS
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageStaticConfigWrongSrcAddress)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0033};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint_different_addr = std::make_pair("192.168.1.30", 0x8157);
    ip_endpoint_t dst_endpoint                = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint_different_addr,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_SRC_ADDRESS, ret);

    ip_endpoint_t src_endpoint_different_port = std::make_pair("192.168.1.20", 0x8156);

    ret = someip_validator::validate_someip_message(msg_vec,
                                                    false,
                                                    src_endpoint_different_port,
                                                    dst_endpoint,
                                                    instance_id,
                                                    major,
                                                    is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_SRC_ADDRESS, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_UNKNOWN_METHOD for unknown Signal Based
/// Event ID
///
/// Expected:
/// - return_code is equal to e_return_code::E_UNKNOWN_METHOD
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageUnknownSignalBasedEventID)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x03, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{true};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_UNKNOWN_METHOD, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for event message with wrong
/// transport protocol
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageEventWrongTransportProtocol)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         true,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for signal based event message
/// with wrong transport protocol
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageSignalBasedWrongTransportProtocol)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{true};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         true,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for request message with wrong
/// transport protocol
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageRequestWrongTransportProtocol)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         true,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for response message with wrong
/// transport protocol
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageResponseWrongTransportProtocol)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0x80, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         true,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_INTERFACE_VERSION for wrong
/// interface version
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_INTERFACE_VERSION
///
TEST_F(SomeIpValidatorTest, ValidateSomeIpMessageWrongVersion)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_INTERFACE_VERSION, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_PROTOCOL_VERSION for wrong
/// protocol version
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_PROTOCOL_VERSION
///
TEST_F(SomeIpValidatorTest, ValidateSomeIpMessageWrongProtocolVersion)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_PROTOCOL_VERSION, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_MESSAGE_TYPE for wrong message type
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_MESSAGE_TYPE
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageWrongMessageType)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x0f, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_MESSAGE_TYPE, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_MESSAGE_TYPE for event message
/// with wrong message type
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_MESSAGE_TYPE
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageEventWrongMessageType)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_MESSAGE_TYPE, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_MESSAGE_TYPE for event message
/// with unknown message type
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_MESSAGE_TYPE
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageEventUnknownMessageType)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0xff, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_MESSAGE_TYPE, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_WRONG_MESSAGE_TYPE for method message
/// with wrong message type
///
/// Expected:
/// - return_code is equal to e_return_code::E_WRONG_MESSAGE_TYPE
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageMethodWrongMessageType)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_WRONG_MESSAGE_TYPE, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for event message with invalid
/// return code
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageEventInvalidReturnCode)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x01, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for request message with invalid
/// return code
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageRequestInvalidReturnCode)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for error message with
/// E_OK (0x00) for invalid return code
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageErrorEOKReturnCode)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0x81, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for error message with
/// Reserved (0x20) for invalid return code
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageErrorReservedReturnCode)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0x81, 0x20, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for response message with
/// wrong request ID
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageWrongRequestID)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x80, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for request message with
/// wrong session ID
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageWrongSessionID)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_NOT_OK for event message with
/// wrong client ID
///
/// Expected:
/// - return_code is equal to e_return_code::E_NOT_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageWrongClientID)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_NOT_OK, ret);
}

///
/// @brief Tests that checks if validate_message returns e_return_code::E_OK for an event without payload
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
/// @note: see AR SOMEIP Protocol Specification R21-11 / section 4.1.2.10 Payload [variable size]
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageEventNoPayload)
{
    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x00};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if is_valid_service returns e_return_code::E_UNKNOWN_SERVICE for events
/// message with wrong service id
///
/// Expected:
/// - return_code is equal to e_return_code::E_UNKNOWN_SERVICE
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageEventInvalidService)
{
    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x62, 0x80, 0x01, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x00};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_UNKNOWN_SERVICE, ret);
}

///
/// @brief Tests that checks if is_valid_service returns e_return_code::E_UNKNOWN_SERVICE for response
/// message with wrong service id
///
/// Expected:
/// - return_code is equal to e_return_code::E_UNKNOWN_SERVICE
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageResponseInvalidService)
{
    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x62, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x80, 0x00};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_UNKNOWN_SERVICE, ret);
}

///
/// @brief Tests that checks if validate_message returns e_return_code::E_OK for a signal based event
/// message without payload
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
/// @note: see AR SOMEIP Protocol Specification R21-11 / section 4.1.2.10 Payload [variable size]
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageSignalBasedEventNoPayload)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x00};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{true};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid event message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidEventMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid TP event message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidTPEventMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x05, 0x7c, 0x00, 0x00,
                                       0x00, 0x01, 0x01, 0x01, 0x22, 0x00, 0x00, 0x00, 0x00, 0x01};

    // generate payload for TP message
    for (int counter = 0; counter < 1392; counter++)
    {
        msg_vec.push_back(0xff);
    };

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for wrong protocol value in msg_vec
/// of signal based event message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageSignalBasedWrongProtocolVersion)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{true};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for wrong interface value in msg_vec
/// of signal based event message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageSignalBasedWrongVersion)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{true};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid request message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidRequestMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid TP requests message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidTPRequestMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x05, 0x7c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x20, 0x00, 0x00, 0x00, 0x00, 0x01};

    // generate payload for TP message
    for (int counter = 0; counter < 1392; counter++)
    {
        msg_vec.push_back(0xff);
    };

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid request_no_return message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidRequestNoReturnMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x01, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid TP request_no_return message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidTPRequestNoReturnMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x05, 0x7c, 0x00, 0x01,
                                       0x00, 0x01, 0x01, 0x01, 0x21, 0x00, 0x00, 0x00, 0x00, 0x01};

    // generate payload for TP message
    for (int counter = 0; counter < 1392; counter++)
    {
        msg_vec.push_back(0xff);
    };

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid response message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidResponseMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0x80, 0x00, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid TP response message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidTPResponseMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x05, 0x7c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0xa0, 0x00, 0x00, 0x00, 0x00, 0x01};

    // generate payload for TP message
    for (int counter = 0; counter < 1392; counter++)
    {
        msg_vec.push_back(0xff);
    };

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for response message with unknown
/// return code
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageResponseUnknownReturnCode)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0x80, 0xff, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid error message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidErrorMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0x81, 0x01, 0xff, 0xff, 0xff, 0xff};

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

///
/// @brief Tests that checks if validate_someip_message returns e_return_code::E_OK for valid TP error message
///
/// Expected:
/// - return_code is equal to e_return_code::E_OK
///
TEST_F(SomeIpValidatorTest, ValidateSomeipMessageValidTPErrorMessage)
{
    ara::core::Vector<uint8_t> msg_vec{0x00, 0x63, 0x0c, 0x12, 0x00, 0x00, 0x05, 0x7c, 0x00, 0x3c,
                                       0x00, 0x01, 0x01, 0x01, 0xa1, 0x01, 0x00, 0x00, 0x00, 0x01};

    // generate payload for TP message
    for (int counter = 0; counter < 1392; counter++)
    {
        msg_vec.push_back(0xff);
    };

    instance_id_t instance_id{0x0013};
    major_version_t major{0x01};

    // endpoint option for received message
    ip_endpoint_t src_endpoint = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint = std::make_pair("192.168.1.10", 0x1771);
    bool is_signalBased{false};

    auto ret = someip_validator::validate_someip_message(msg_vec,
                                                         false,
                                                         src_endpoint,
                                                         dst_endpoint,
                                                         instance_id,
                                                         major,
                                                         is_signalBased);

    EXPECT_EQ(e_return_code::E_OK, ret);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
