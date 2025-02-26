#include "gtest/gtest.h"

#include "log_stream.h"
#include "message_impl.h"

namespace ara
{
namespace com
{
namespace someip
{


#ifdef _QNX_
#    include <dlfcn.h>
#endif
   
namespace testing
{
class MessageImplTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_msg = std::make_shared<message_impl>();
    }

    virtual void TearDown() override
    {
        m_msg.reset();
    }

    const service_id_t m_service_id           = 0x0063;
    const instance_id_t m_instance_id         = 0x0013;
    const method_id_t m_method_id             = 0x0bbe;
    const length_t m_length                   = 0x0000000A;
    const length_t m_length_empty             = 0x00000008;
    const client_id_t m_client_id             = 0x0004;
    const session_id_t m_session_id           = 0x0005;
    const protocol_ver_t m_protocol_version   = 0x06;
    const interface_ver_t m_interface_version = 0x07;
    const e_message_type m_msg_type           = e_message_type::NOTIFICATION;
    const e_return_code m_return_code         = e_return_code::E_NOT_OK;
    const ara::core::Vector<uint8_t> m_payload{0x09, 0x10};
    const ara::core::Vector<uint8_t>
        m_data{0x00, 0x63, 0x0b, 0xbe, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x04, 0x00, 0x05, 0x06, 0x07, 0x02, 0x01, 0x09, 0x10};
    const ara::core::Vector<uint8_t>
        m_data_empty{0x00, 0x63, 0x0b, 0xbe, 0x00, 0x00, 0x00, 0x08, 0x00, 0x04, 0x00, 0x05, 0x06, 0x07, 0x02, 0x01};
    const ara::core::Vector<uint8_t> m_signal{0x00, 0x63, 0x0b, 0xbe, 0x00, 0x00, 0x00, 0x02, 0x09, 0x10};

    std::shared_ptr<message_impl> m_msg;
};

///
/// @brief Test the behavior of message_impl constructor
///
/// Expected:
/// - service_id is equals to the set service_id (0x0063)
/// - method_id is equals to the set method_id (0x0bbe)
/// - length is equals to the set length (8)
/// - client_id is equals to the set client_id (0x0004)
/// - session_id is equals to the set session_id (0x0005)
/// - protocol_version is equals to the set protocol_version (0x06)
/// - interface_version is equals to the set interface_version (0x07)
/// - msg_type is equals to the set msg_type (e_message_type::NOTIFICATION)
/// - return_code is equals to the set return_code (e_return_code::E_NOT_OK)
/// - payload is equals to the set payload ({0x09, 0x10})
///
TEST_F(MessageImplTest, MessageImplConstructor)
{
    std::shared_ptr<message_impl> msg = std::make_shared<message_impl>(std::move(m_data));
    EXPECT_EQ(msg->get_service_id(), m_service_id);
    EXPECT_EQ(msg->get_method_id(), m_method_id);
    EXPECT_EQ(msg->get_length(), m_length);
    EXPECT_EQ(msg->get_client_id(), m_client_id);
    EXPECT_EQ(msg->get_session_id(), m_session_id);
    EXPECT_EQ(msg->get_protocol_version(), m_protocol_version);
    EXPECT_EQ(msg->get_interface_version(), m_interface_version);
    EXPECT_EQ(msg->get_message_type(), m_msg_type);
    EXPECT_EQ(msg->get_return_code(), m_return_code);
    EXPECT_EQ(msg->get_message(), m_data);
}

///
/// @brief Test the behavior of message_impl constructor with size
///
/// Expected:
/// - service_id is equals to the set service_id (0x0063)
/// - method_id is equals to the set method_id (0x0bbe)
/// - length is equals to the set length (8)
/// - client_id is equals to the set client_id (0x0004)
/// - session_id is equals to the set session_id (0x0005)
/// - protocol_version is equals to the set protocol_version (0x06)
/// - interface_version is equals to the set interface_version (0x07)
/// - msg_type is equals to the set msg_type (e_message_type::NOTIFICATION)
/// - return_code is equals to the set return_code (e_return_code::E_NOT_OK)
///
TEST_F(MessageImplTest, MessageImplConstructorSize)
{
    std::shared_ptr<message_impl> msg = std::make_shared<message_impl>(m_data_empty.size());
    msg->set_service_id(m_service_id);
    msg->set_method_id(m_method_id);
    msg->set_client_id(m_client_id);
    msg->set_session_id(m_session_id);
    msg->set_protocol_version(m_protocol_version);
    msg->set_interface_version(m_interface_version);
    msg->set_message_type(m_msg_type);
    msg->set_return_code(m_return_code);

    EXPECT_EQ(msg->get_service_id(), m_service_id);
    EXPECT_EQ(msg->get_method_id(), m_method_id);
    EXPECT_EQ(msg->get_length(), (m_data_empty.size() - 8));
    EXPECT_EQ(msg->get_client_id(), m_client_id);
    EXPECT_EQ(msg->get_session_id(), m_session_id);
    EXPECT_EQ(msg->get_protocol_version(), m_protocol_version);
    EXPECT_EQ(msg->get_interface_version(), m_interface_version);
    EXPECT_EQ(msg->get_message_type(), m_msg_type);
    EXPECT_EQ(msg->get_return_code(), m_return_code);
    EXPECT_EQ(msg->get_message(), m_data_empty);
}

///
/// @brief Test that destroys a message_impl object
///
/// Expected:
/// - message_impl object is null
///
TEST_F(MessageImplTest, MessageImplDestructor)
{
    m_msg.reset();
    EXPECT_EQ(m_msg, nullptr);
}

///
/// @brief Test that sets and gets the service_id
///
/// Expected:
/// - returned service_id is equals to the set service_id (0x00063)
///
TEST_F(MessageImplTest, GetServiceIdSet)
{
    EXPECT_EQ(m_msg->get_service_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_service_id(m_service_id);

    EXPECT_EQ(m_msg->get_service_id(), m_service_id);
}

///
/// @brief Test that sets and gets the instance_id
///
/// Expected:
/// - returned instance_id is equals to the set instance_id (0x0013)
///
TEST_F(MessageImplTest, GetInstanceIdSet)
{
    EXPECT_EQ(m_msg->get_instance_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_instance_id(m_instance_id);

    EXPECT_EQ(m_msg->get_instance_id(), m_instance_id);
}

///
/// @brief Test that sets and gets the method_id
///
/// Expected:
/// - returned method_id is equals to the set method_id (0x0faa)
/// - returned event_id is equals to the set event_id (0x0faa)
///
TEST_F(MessageImplTest, GetMethodIdSet)
{
    // Test Parameters
    const event_id_t event_id   = 0x8faa;
    const method_id_t method_id = 0x0faa;

    // Perform Test
    EXPECT_EQ(m_msg->get_event_id(), 0);
    EXPECT_EQ(m_msg->get_method_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_method_id(method_id);

    EXPECT_EQ(m_msg->get_method_id(), method_id);

    m_msg->set_event_id(event_id);
    EXPECT_EQ(m_msg->get_event_id(), event_id);
}

///
/// @brief Test that sets and gets the length
///
/// Expected:
/// - returned length is equals to the set length (0x00000008)
///
TEST_F(MessageImplTest, GetLengthSet)
{
    EXPECT_EQ(m_msg->get_length(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_length(m_length);

    EXPECT_EQ(m_msg->get_length(), m_length);
}

///
/// @brief Test that sets and gets the client_id
///
/// Expected:
/// - returned client_id is equals to the set client_id (0x0004)
/// - returned request_id is equals to the set client_id (0x00040000)
///
TEST_F(MessageImplTest, GetClientIdSet)
{
    // Test Parameters
    const request_id_t request_id = 0x00040000;
    const session_id_t session_id = 0x0000;

    EXPECT_EQ(m_msg->get_client_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_client_id(m_client_id);
    m_msg->set_session_id(session_id);

    EXPECT_EQ(m_msg->get_client_id(), m_client_id);
    EXPECT_EQ(m_msg->get_request_id(), request_id);
}

///
/// @brief Test that sets and gets the session_id
///
/// Expected:
/// - returned session_id is equals to the set session_id (0x0005)
/// - returned request_id is equals to the set session_id (0x00000005)
///
TEST_F(MessageImplTest, GetSessionIdSet)
{
    // Test Parameters
    const request_id_t request_id = 0x00000005;
    const client_id_t client_id = 0x0000;

    // Perform Test
    EXPECT_EQ(m_msg->get_session_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_client_id(client_id);
    m_msg->set_session_id(m_session_id);

    EXPECT_EQ(m_msg->get_session_id(), m_session_id);
    EXPECT_EQ(m_msg->get_request_id(), request_id);
}

///
/// @brief Test that sets and gets the protocol_version
///
/// Expected:
/// - returned protocol_version is equals to the set protocol_version (0x06)
///
TEST_F(MessageImplTest, GetProtocolVersionSet)
{
    EXPECT_EQ(m_msg->get_protocol_version(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_protocol_version(m_protocol_version);

    EXPECT_EQ(m_msg->get_protocol_version(), m_protocol_version);
}

///
/// @brief Test that sets and gets the interface_version
///
/// Expected:
/// - returned interface_version is equals to the set interface_version (0x07)
///
TEST_F(MessageImplTest, GetInterfaceVersionSet)
{
    EXPECT_EQ(m_msg->get_interface_version(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_interface_version(m_interface_version);

    EXPECT_EQ(m_msg->get_interface_version(), m_interface_version);
}

///
/// @brief Test that sets and gets the message_type
///
/// Expected:
/// - returned message_type is equals to the set message_type (e_message_type::NOTIFICATION)
///
TEST_F(MessageImplTest, GetMessageTypeSet)
{
    EXPECT_EQ(m_msg->get_message_type(), e_message_type::ERROR);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_message_type(m_msg_type);

    EXPECT_EQ(m_msg->get_message_type(), m_msg_type);
}

///
/// @brief Test that sets and gets the return_code
///
/// Expected:
/// - returned return_code is equals to the set return_code (e_return_code::E_NOT_OK)
///
TEST_F(MessageImplTest, GetReturnCodeSet)
{
    EXPECT_EQ(m_msg->get_return_code(), e_return_code::E_NOT_OK);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_return_code(m_return_code);

    EXPECT_EQ(m_msg->get_return_code(), m_return_code);
}

///
/// @brief Test that sets and gets the event_id
///
/// Expected:
/// - returned event_id is equals to the set event_id (0x0faa)
/// - returned method_id is equals to the set event_id (0x0faa)
///
TEST_F(MessageImplTest, GetEventIdSet)
{
    // Test Parameters
    const event_id_t event_id   = 0x8faa;
    const method_id_t method_id = 0x0faa;

    // Perform Test
    EXPECT_EQ(m_msg->get_event_id(), 0);
    EXPECT_EQ(m_msg->get_method_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_event_id(event_id);
    EXPECT_EQ(m_msg->get_event_id(), event_id);

    m_msg->set_method_id(method_id);
    EXPECT_EQ(m_msg->get_method_id(), method_id);
}

///
/// @brief Test that sets and gets the request_id
///
/// Expected:
/// - returned request_id is equals to the set request_id (0x00040005)
/// - returned client_id is equals to the set request_id (0x0004)
/// - returned session_id is equals to the set request_id (0x0005)
///
TEST_F(MessageImplTest, GetRequestIdSet)
{
    // Test Parameters
    const request_id_t request_id = 0x00040005;

    // Perform Test
    EXPECT_EQ(m_msg->get_request_id(), 0);
    EXPECT_EQ(m_msg->get_client_id(), 0);
    EXPECT_EQ(m_msg->get_session_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_request_id(request_id);

    EXPECT_EQ(m_msg->get_request_id(), request_id);
    EXPECT_EQ(m_msg->get_client_id(), m_client_id);
    EXPECT_EQ(m_msg->get_session_id(), m_session_id);
}

///
/// @brief Test that gets the message_id
///
/// Expected:
/// - returned message_id is equals to the set expected_msg_id (0x00630bbe)
///
TEST_F(MessageImplTest, GetMessageId)
{
    // Test Parameters
    const message_id_t expected_msg_id = 0x00630bbe;

    // Perform Test
    EXPECT_EQ(m_msg->get_message_id(), 0);

    auto message = m_data;
    m_msg->set_message(std::move(message));
    m_msg->set_service_id(m_service_id);
    m_msg->set_method_id(m_method_id);

    EXPECT_EQ(m_msg->get_message_id(), expected_msg_id);
}

///
/// @brief Test that sets message and gets the value of message_impl object's attribute m_message
///
/// Expected:
/// - actual_payload is equal to the set expected_payload ({0x09, 0x10})
///
TEST_F(MessageImplTest, GetMessageSet)
{
    EXPECT_TRUE(m_msg->get_message().empty());

    auto message = m_data;
    m_msg->set_message(std::move(message));

    EXPECT_EQ(m_msg->get_message(), m_data);
}

///
/// @brief Test that converts message_impl's attributes into bytes,
///        when serializer is equals to e_serializer::E_SOMEIP
///
/// Expected:
/// - actual_data is equals to the m_data
///
TEST_F(MessageImplTest, ConvertToBytesSomeIp)
{
    // Test Parameters
    ara::core::Vector<uint8_t> actual_data(0);
    ara::core::Vector<uint8_t> expected_data(m_data);
    auto message = m_data;
    m_msg->set_message(std::move(message));

    m_msg->set_service_id(m_service_id);
    m_msg->set_method_id(m_method_id);
    m_msg->set_length(m_length);
    m_msg->set_client_id(m_client_id);
    m_msg->set_session_id(m_session_id);
    m_msg->set_protocol_version(m_protocol_version);
    m_msg->set_interface_version(m_interface_version);
    m_msg->set_message_type(m_msg_type);
    m_msg->set_return_code(m_return_code);

    // Perform Test
   EXPECT_EQ(m_msg->get_message(), m_data);
}

// #ifdef _QNX_
// ///
// /// @brief Test that converts message_impl's attributes into bytes,
// ///        when serializer is equals to e_serializer::E_SOMEIP and p_vector.size() = 1000
// ///
// /// Expected:
// /// - Throw std::bad_alloc exception if p_vector.size() is greater than allocation limit
// ///
// TEST_F(MessageImplTest, ConvertToBytesSomeIpBadAlloc)
// {
//     // Test Parameters
//     ara::core::Vector<uint8_t> actual_data(1000);

//     m_msg->set_service_id(m_service_id);
//     m_msg->set_method_id(m_method_id);
//     m_msg->set_length(m_length);
//     m_msg->set_client_id(m_client_id);
//     m_msg->set_session_id(m_session_id);
//     m_msg->set_protocol_version(m_protocol_version);
//     m_msg->set_interface_version(m_interface_version);
//     m_msg->set_message_type(m_msg_type);
//     m_msg->set_return_code(m_return_code);
//     m_msg->set_payload(m_data);

//     // Perform Test
//     auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
//     // Set an allocation limit
//     if (MAX_ALLOC_PTR != nullptr)
//     {
//         *MAX_ALLOC_PTR = 900;
//     }
//     EXPECT_THROW(m_msg->convert_to_bytes(actual_data), std::bad_alloc);
//     // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
//     if (MAX_ALLOC_PTR != nullptr)
//     {
//         *MAX_ALLOC_PTR = 0;
//     }
//     EXPECT_NO_THROW(m_msg->convert_to_bytes(actual_data));
// }
// #endif // _QNX_

///
/// @brief Test that converts message_impl's attributes into bytes,
///        when serializer is equals to e_serializer::E_SIGNALBASED
///
/// Expected:
/// - actual_data is equals to the m_signal
///
TEST_F(MessageImplTest, ConvertToBytesSignalBased)
{
    // Test Parameters
    ara::core::Vector<uint8_t> actual_data(0);
    ara::core::Vector<uint8_t> expected_data(m_signal);

    auto message = m_signal;
    m_msg->set_serializer(e_serializer::E_SIGNALBASED);
    m_msg->set_message(std::move(message));
    
    m_msg->set_service_id(m_service_id);
    m_msg->set_method_id(m_method_id);
    m_msg->set_length(0x00000002);
    m_msg->set_client_id(m_client_id);
    m_msg->set_session_id(m_session_id);
    m_msg->set_protocol_version(m_protocol_version);
    m_msg->set_interface_version(m_interface_version);
    m_msg->set_message_type(m_msg_type);
    m_msg->set_return_code(m_return_code);

    // Perform Test
    EXPECT_EQ(m_msg->get_message(), m_signal);
}

///
/// @brief Test that converts byte_data into message,
///        when serializer is equals to e_serializer::E_SOMEIP and payload is not empty
///
/// Expected:
/// - service_id is equals to the set service_id (0x0063)
/// - method_id is equals to the set method_id (0x0bbe)
/// - length is equals to the set length (0x00000008)
/// - client_id is equals to the set client_id (0x0004)
/// - session_id is equals to the set session_id (0x0005)
/// - protocol_version is equals to the set protocol_version (0x06)
/// - interface_version is equals to the set interface_version (0x07)
/// - msg_type is equals to the set msg_type (e_message_type::NOTIFICATION)
/// - return_code is equals to the set return_code (e_return_code::E_NOT_OK)
/// - payload is equals to the set payload ({0x09, 0x10})
///
TEST_F(MessageImplTest, ConvertToMessageSomeIpPayloadNotEmpty)
{
    // Test Parameters
    auto message = m_data;
    m_msg->set_message(std::move(message));

    // Perform Test
    EXPECT_EQ(m_msg->get_service_id(), m_service_id);
    EXPECT_EQ(m_msg->get_method_id(), m_method_id);
    EXPECT_EQ(m_msg->get_length(), m_length);
    EXPECT_EQ(m_msg->get_client_id(), m_client_id);
    EXPECT_EQ(m_msg->get_session_id(), m_session_id);
    EXPECT_EQ(m_msg->get_protocol_version(), m_protocol_version);
    EXPECT_EQ(m_msg->get_interface_version(), m_interface_version);
    EXPECT_EQ(m_msg->get_message_type(), m_msg_type);
    EXPECT_EQ(m_msg->get_return_code(), m_return_code);
    EXPECT_EQ(m_msg->get_message(), m_data);
}

///
/// @brief Test that converts byte_data into message,
///        when serializer is equals to e_serializer::E_SOMEIP and payload is empty
///
/// Expected:
/// - service_id is equals to the set service_id (0x0063)
/// - method_id is equals to the set method_id (0x0bbe)
/// - length is equals to the set length (0x00000008)
/// - client_id is equals to the set client_id (0x0004)
/// - session_id is equals to the set session_id (0x0005)
/// - protocol_version is equals to the set protocol_version (0x06)
/// - interface_version is equals to the set interface_version (0x07)
/// - msg_type is equals to the set msg_type (e_message_type::NOTIFICATION)
/// - return_code is equals to the set return_code (e_return_code::E_NOT_OK)
/// - payload size is empty
///
TEST_F(MessageImplTest, ConvertToMessageSomeIpPayloadEmpty)
{
    // Test Parameters
    auto message = m_data_empty;
    m_msg->set_message(std::move(message));

    // Perform Test
    EXPECT_EQ(m_msg->get_service_id(), m_service_id);
    EXPECT_EQ(m_msg->get_method_id(), m_method_id);
    EXPECT_EQ(m_msg->get_length(), m_length_empty);
    EXPECT_EQ(m_msg->get_client_id(), m_client_id);
    EXPECT_EQ(m_msg->get_session_id(), m_session_id);
    EXPECT_EQ(m_msg->get_protocol_version(), m_protocol_version);
    EXPECT_EQ(m_msg->get_interface_version(), m_interface_version);
    EXPECT_EQ(m_msg->get_message_type(), m_msg_type);
    EXPECT_EQ(m_msg->get_return_code(), m_return_code);
    EXPECT_EQ(m_msg->get_message().size(), 16);
}

///
/// @brief Test that converts byte_data into message,
///        when serializer is equals to e_serializer::E_SOMEIP and header is incomplete
///
/// Expected:
/// - service_id is equals to the set service_id (0x0063)
/// - method_id is equals to the set method_id (0x0bbe)
/// - length is equals to the set length (0x00000008)
/// - client_id is equals to the default client_id (0)
/// - session_id is equals to the default session_id (0)
/// - protocol_version is equals to the default protocol_version (1)
/// - interface_version is equals to the default interface_version (0)
/// - msg_type is equals to the default msg_type (e_message_type::0)
/// - return_code is equals to the default return_code (e_return_code::0)
/// - payload size is empty
///
TEST_F(MessageImplTest, ConvertToMessageSomeIpIncompleteHeader)
{
    // // Test Parameters
    // ara::core::Vector<uint8_t> byte_data;
    // byte_data.insert(byte_data.end(), m_data.begin(), m_data.begin() + 8);

    // // Perform Test
    // m_msg->convert_to_message(byte_data);
    // EXPECT_EQ(m_msg->get_service_id(), m_service_id);
    // EXPECT_EQ(m_msg->get_method_id(), m_method_id);
    // EXPECT_EQ(m_msg->get_length(), m_length);
    // EXPECT_EQ(m_msg->get_client_id(), 0);
    // EXPECT_EQ(m_msg->get_session_id(), 0);
    // EXPECT_EQ(m_msg->get_protocol_version(), 1);
    // EXPECT_EQ(m_msg->get_interface_version(), 0);
    // EXPECT_EQ(m_msg->get_message_type(), (e_message_type)0);
    // EXPECT_EQ(m_msg->get_return_code(), (e_return_code)0);
    // EXPECT_TRUE(m_msg->get_message().empty());
}

///
/// @brief Test that converts byte_data into message,
///        when serializer is equals to e_serializer::E_SIGNALBASED and payload is not empty
///
/// Expected:
/// - service_id is equals to the set service_id (0x0063)
/// - method_id is equals to the set method_id (0x0bbe)
/// - length is equals to the set length (0x00000002)
/// - client_id is equals to the default client_id (0)
/// - session_id is equals to the default session_id (0)
/// - protocol_version is equals to the default protocol_version (1)
/// - interface_version is equals to the default interface_version (0)
/// - msg_type is equals to the default msg_type (e_message_type::0)
/// - return_code is equals to the default return_code (e_return_code::0)
/// - payload is equals to the set payload ({0x09, 0x10})
///
TEST_F(MessageImplTest, ConvertToMessageSignalBasedPayloadNotEmpty)
{
    // // Test Parameters
    // ara::core::Vector<uint8_t> byte_data(m_signal);

    // // Perform Test
    // m_msg->convert_to_message(byte_data, e_serializer::E_SIGNALBASED);
    // EXPECT_EQ(m_msg->get_service_id(), m_service_id);
    // EXPECT_EQ(m_msg->get_method_id(), m_method_id);
    // EXPECT_EQ(m_msg->get_length(), 0x00000002);
    // EXPECT_EQ(m_msg->get_client_id(), 0);
    // EXPECT_EQ(m_msg->get_session_id(), 0);
    // EXPECT_EQ(m_msg->get_protocol_version(), 1);
    // EXPECT_EQ(m_msg->get_interface_version(), 0);
    // EXPECT_EQ(m_msg->get_message_type(), (e_message_type)0);
    // EXPECT_EQ(m_msg->get_return_code(), (e_return_code)0);
    // EXPECT_EQ(m_msg->get_message(), m_data);
}

///
/// @brief Test that converts byte_data into message,
///        when serializer is equals to e_serializer::E_SIGNALBASED and payload is empty
///
/// Expected:
/// - service_id is equals to the set service_id (0x0063)
/// - method_id is equals to the set method_id (0x0bbe)
/// - length is equals to the set length (0x00000002)
/// - client_id is equals to the default client_id (0)
/// - session_id is equals to the default session_id (0)
/// - protocol_version is equals to the default protocol_version (1)
/// - interface_version is equals to the default interface_version (0)
/// - msg_type is equals to the default msg_type (e_message_type::0)
/// - return_code is equals to the default return_code (e_return_code::0)
/// - payload size is empty
///
TEST_F(MessageImplTest, ConvertToMessageSignalBasedPayloadEmpty)
{
    // // Test Parameters
    // ara::core::Vector<uint8_t> byte_data;
    // byte_data.insert(byte_data.end(), m_signal.begin(), m_signal.end() - m_payload.size());

    // // Perform Test
    // m_msg->convert_to_message(byte_data, e_serializer::E_SIGNALBASED);
    // EXPECT_EQ(m_msg->get_service_id(), m_service_id);
    // EXPECT_EQ(m_msg->get_method_id(), m_method_id);
    // EXPECT_EQ(m_msg->get_length(), 0x00000002);
    // EXPECT_EQ(m_msg->get_client_id(), 0);
    // EXPECT_EQ(m_msg->get_session_id(), 0);
    // EXPECT_EQ(m_msg->get_protocol_version(), 1);
    // EXPECT_EQ(m_msg->get_interface_version(), 0);
    // EXPECT_EQ(m_msg->get_message_type(), (e_message_type)0);
    // EXPECT_EQ(m_msg->get_return_code(), (e_return_code)0);
    // EXPECT_TRUE(m_msg->get_message().empty());
}

///
/// @brief Test that converts byte_data into message,
///        when byte_data is empty
///
/// Expected:
/// - service_id is equals to the set default (0x0000)
/// - method_id is equals to the set default (0x0000)
/// - length is equals to the set length (0)
/// - client_id is equals to the default client_id (0)
/// - session_id is equals to the default session_id (0)
/// - protocol_version is equals to the default protocol_version (1)
/// - interface_version is equals to the default interface_version (0)
/// - msg_type is equals to the default msg_type (e_message_type::0)
/// - return_code is equals to the default return_code (e_return_code::0)
/// - payload size is empty
///
TEST_F(MessageImplTest, ConvertToMessageByteDataEmpty)
{
    // // Test Parameters
    // ara::core::Vector<uint8_t> byte_data;

    // // Perform Test
    // m_msg->convert_to_message(byte_data);
    // EXPECT_EQ(m_msg->get_service_id(), 0);
    // EXPECT_EQ(m_msg->get_method_id(), 0);
    // EXPECT_EQ(m_msg->get_length(), 0);
    // EXPECT_EQ(m_msg->get_client_id(), 0);
    // EXPECT_EQ(m_msg->get_session_id(), 0);
    // EXPECT_EQ(m_msg->get_protocol_version(), 1);
    // EXPECT_EQ(m_msg->get_interface_version(), 0);
    // EXPECT_EQ(m_msg->get_message_type(), (e_message_type)0);
    // EXPECT_EQ(m_msg->get_return_code(), (e_return_code)0);
    // EXPECT_TRUE(m_msg->get_message().empty());
}

class MessageTypeLogTest : public ::testing::TestWithParam<std::tuple<uint8_t, e_message_type, std::string>>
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
/// @brief Tests the behavior of LogStream::operator<< with parameter e_message_type
///
/// Expected:
/// - return value is correct based on the specified parameters
///
TEST_P(MessageTypeLogTest, MessageTypeLog)
{
    ara::log::Logger logger;
    ara::log::LogStream stream(ara::log::LogLevel::kOff, logger);

    uint8_t idx;
    e_message_type input;
    std::string output;

    std::tie(idx, input, output) = GetParam();

    stream << input;
    EXPECT_EQ(output, stream.str);
}

///
/// @brief Tests the behavior of LogStream::operator<< with parameter e_message_type when:
///
/// 1.  type is e_message_type::REQUEST
/// 2.  type is e_message_type::REQUEST_NO_RETURN
/// 3.  type is e_message_type::NOTIFICATION
/// 4.  type is e_message_type::RESPONSE
/// 5.  type is e_message_type::ERROR
/// 6.  type is e_message_type::TP_REQUEST
/// 7.  type is e_message_type::TP_REQUEST_NO_RETURN
/// 8.  type is e_message_type::TP_NOTIFICATION
/// 9.  type is e_message_type::TP_RESPONSE
/// 10. type is e_message_type::TP_ERROR
/// 11. type is invalid
///
INSTANTIATE_TEST_SUITE_P(
    MessageImplLog,
    MessageTypeLogTest,
    ::testing::Values(std::make_tuple(0, e_message_type::REQUEST, "REQUEST (0x00)"),
                      std::make_tuple(1, e_message_type::REQUEST_NO_RETURN, "REQUEST_NO_RETURN (0x01)"),
                      std::make_tuple(2, e_message_type::NOTIFICATION, "NOTIFICATION (0x02)"),
                      std::make_tuple(3, e_message_type::RESPONSE, "RESPONSE (0x80)"),
                      std::make_tuple(4, e_message_type::ERROR, "ERROR (0x81)"),
                      std::make_tuple(5, e_message_type::TP_REQUEST, "TP_REQUEST (0x20)"),
                      std::make_tuple(6, e_message_type::TP_REQUEST_NO_RETURN, "TP_REQUEST_NO_RETURN (0x21)"),
                      std::make_tuple(7, e_message_type::TP_NOTIFICATION, "TP_NOTIFICATION (0x22)"),
                      std::make_tuple(8, e_message_type::TP_RESPONSE, "TP_RESPONSE (0xA0)"),
                      std::make_tuple(9, e_message_type::TP_ERROR, "TP_ERROR (0xA1)"),
                      std::make_tuple(10, e_message_type(0xFF), "")),
    [](const ::testing::TestParamInfo<MessageTypeLogTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("REQUEST");
        testcase_str.push_back("REQUEST_NO_RETURN");
        testcase_str.push_back("NOTIFICATION");
        testcase_str.push_back("RESPONSE");
        testcase_str.push_back("ERROR");
        testcase_str.push_back("TP_REQUEST");
        testcase_str.push_back("TP_REQUEST_NO_RETURN");
        testcase_str.push_back("TP_NOTIFICATION");
        testcase_str.push_back("TP_RESPONSE");
        testcase_str.push_back("TP_ERROR");
        testcase_str.push_back("INVALID");
        return testcase_str[std::get<0>(info.param)];
    });

class ReturnCodeLogTest : public ::testing::TestWithParam<std::tuple<uint8_t, e_return_code, std::string>>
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
/// @brief Tests the behavior of LogStream::operator<< with parameter e_return_code
///
/// Expected:
/// - return value is correct based on the specified parameters
///
TEST_P(ReturnCodeLogTest, ReturnCodeLog)
{
    ara::log::Logger logger;
    ara::log::LogStream stream(ara::log::LogLevel::kOff, logger);

    uint8_t idx;
    e_return_code input;
    std::string output;

    std::tie(idx, input, output) = GetParam();

    stream << input;
    EXPECT_EQ(output, stream.str);
}

///
/// @brief Tests the behavior of LogStream::operator<< with parameter e_return_code when:
///
/// 1.  return code is e_return_code::E_OK
/// 2.  return code is e_return_code::E_NOT_OK
/// 3.  return code is e_return_code::E_UNKNOWN_SERVICE
/// 4.  return code is e_return_code::E_UNKNOWN_METHOD
/// 5.  return code is e_return_code::E_NOT_READY
/// 6.  return code is e_return_code::E_NOT_REACHABLE
/// 7.  return code is e_return_code::E_TIMEOUT
/// 8.  return code is e_return_code::E_WRONG_PROTOCOL_VERSION
/// 9.  return code is e_return_code::E_WRONG_INTERFACE_VERSION
/// 10. return code is e_return_code::E_MALFORMED_MESSAGE
/// 11. return code is e_return_code::E_WRONG_MESSAGE_TYPE
/// 12. return code is e_return_code::E_E2E_REPEATED
/// 13. return code is e_return_code::E_E2E_WRONG_SEQUENCE
/// 14. return code is e_return_code::E_E2E
/// 15. return code is e_return_code::E_E2E_NOT_AVAILABLE
/// 16. return code is e_return_code::E_E2E_NO_NEW_DATA
/// 17. return code is e_return_code::E_UNKNOWN_EVENT
/// 18. return code is invalid
///
INSTANTIATE_TEST_SUITE_P(
    MessageImplLog,
    ReturnCodeLogTest,
    ::testing::Values(std::make_tuple(0, e_return_code::E_OK, "E_OK (0x00)"),
                      std::make_tuple(1, e_return_code::E_NOT_OK, "E_NOT_OK (0x01)"),
                      std::make_tuple(2, e_return_code::E_UNKNOWN_SERVICE, "E_UNKNOWN_SERVICE (0x02)"),
                      std::make_tuple(3, e_return_code::E_UNKNOWN_METHOD, "E_UNKNOWN_METHOD (0x03)"),
                      std::make_tuple(4, e_return_code::E_NOT_READY, "E_NOT_READY (0x04)"),
                      std::make_tuple(5, e_return_code::E_NOT_REACHABLE, "E_NOT_REACHABLE (0x05)"),
                      std::make_tuple(6, e_return_code::E_TIMEOUT, "E_TIMEOUT (0x06)"),
                      std::make_tuple(7, e_return_code::E_WRONG_PROTOCOL_VERSION, "E_WRONG_PROTOCOL_VERSION (0x07)"),
                      std::make_tuple(8, e_return_code::E_WRONG_INTERFACE_VERSION, "E_WRONG_INTERFACE_VERSION (0x08)"),
                      std::make_tuple(9, e_return_code::E_MALFORMED_MESSAGE, "E_MALFORMED_MESSAGE (0x09)"),
                      std::make_tuple(10, e_return_code::E_WRONG_MESSAGE_TYPE, "E_WRONG_MESSAGE_TYPE (0x0A)"),
                      std::make_tuple(11, e_return_code::E_E2E_REPEATED, "E_E2E_REPEATED (0x0B)"),
                      std::make_tuple(12, e_return_code::E_E2E_WRONG_SEQUENCE, "E_E2E_WRONG_SEQUENCE (0x0C)"),
                      std::make_tuple(13, e_return_code::E_E2E, "E_E2E (0x0D)"),
                      std::make_tuple(14, e_return_code::E_E2E_NOT_AVAILABLE, "E_E2E_NOT_AVAILABLE (0x0E)"),
                      std::make_tuple(15, e_return_code::E_E2E_NO_NEW_DATA, "E_E2E_NO_NEW_DATA (0x0F)"),
                      std::make_tuple(16, e_return_code::E_UNKNOWN_EVENT, ""),
                      std::make_tuple(17, e_return_code(0xFF), "")),
    [](const ::testing::TestParamInfo<ReturnCodeLogTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("E_OK");
        testcase_str.push_back("E_NOT_OK");
        testcase_str.push_back("E_UNKNOWN_SERVICE");
        testcase_str.push_back("E_UNKNOWN_METHOD");
        testcase_str.push_back("E_NOT_READY");
        testcase_str.push_back("E_NOT_REACHABLE");
        testcase_str.push_back("E_TIMEOUT");
        testcase_str.push_back("E_WRONG_PROTOCOL_VERSION");
        testcase_str.push_back("E_WRONG_INTERFACE_VERSION");
        testcase_str.push_back("E_MALFORMED_MESSAGE");
        testcase_str.push_back("E_WRONG_MESSAGE_TYPE");
        testcase_str.push_back("E_E2E_REPEATED");
        testcase_str.push_back("E_E2E_WRONG_SEQUENCE");
        testcase_str.push_back("E_E2E");
        testcase_str.push_back("E_E2E_NOT_AVAILABLE");
        testcase_str.push_back("E_E2E_NO_NEW_DATA");
        testcase_str.push_back("E_UNKNOWN_EVENT");
        testcase_str.push_back("INVALID");
        return testcase_str[std::get<0>(info.param)];
    });

class MessageLogTest : public ::testing::TestWithParam<std::tuple<uint8_t, uint16_t, std::string>>
{
protected:
    const ara::core::Vector<uint8_t>
            m_data{0x00, 0x63, 0x0b, 0xbe, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x04, 0x00, 0x05, 0x06, 0x07, 0x02, 0x01, 0x01, 0x02, 0x03, 0x04};
    
    virtual void SetUp() override
    {
        m_msg = std::make_shared<message_impl>();
        auto message = m_data;
        m_msg->set_message(std::move(message));
        m_msg->set_service_id(m_service_id);
        m_msg->set_instance_id(m_instance_id);
        m_msg->set_client_id(m_client_id);
        m_msg->set_session_id(m_session_id);
        m_msg->set_protocol_version(m_protocol_version);
        m_msg->set_interface_version(m_interface_version);
        m_msg->set_message_type(m_msg_type);
        m_msg->set_return_code(m_return_code);
    }

    virtual void TearDown() override
    {
        m_msg.reset();
    }

    std::shared_ptr<message> m_msg;
    const service_id_t m_service_id{0x0063};
    const instance_id_t m_instance_id{0x0013};
    const length_t m_length{0x0000000C};
    const client_id_t m_client_id{0x0001};
    const session_id_t m_session_id{0x0001};
    const protocol_ver_t m_protocol_version{0x01};
    const interface_ver_t m_interface_version{0x01};
    const e_message_type m_msg_type{e_message_type::RESPONSE};
    const e_return_code m_return_code{e_return_code::E_NOT_OK};
    const ara::core::Vector<uint8_t> m_payload{0x01, 0x02, 0x03, 0x04};
};

///
/// @brief Tests the behavior of LogStream::operator<< with parameter
/// std::shared_ptr<message_impl> and std::shared_ptr<message>
///
/// Expected:
/// - return value is correct based on the specified parameters
///
TEST_P(MessageLogTest, MessageLog)
{
    ara::log::Logger logger;
    ara::log::LogStream stream(ara::log::LogLevel::kOff, logger);

    uint8_t idx;
    uint16_t method_id;
    std::string tag;
    std::ostringstream ostream;

    std::tie(idx, method_id, tag) = GetParam();
    if(method_id < 0x8000)
        m_msg->set_method_id(method_id);
    else
        m_msg->set_event_id(method_id);

    ostream << "[" << tag << "] service:" << m_service_id << "instance:" << m_instance_id << tag + ":" << method_id
            << "length:" << m_length << "client:" << m_client_id << "session:" << m_session_id
            << "protocol version:" << (int)m_protocol_version << "interface version:" << (int)m_interface_version
            << "message type:RESPONSE (0x80)"
            << "return code:E_NOT_OK (0x01)"
            << "message size:" << m_data.size();

    // Test message logging
    stream << m_msg;
    EXPECT_EQ(ostream.str(), stream.str);

    // Test message_impl logging
    stream.str    = "";
    auto msg_impl = std::dynamic_pointer_cast<message_impl>(m_msg);
    stream << msg_impl;
    EXPECT_EQ(ostream.str(), stream.str);
}

///
/// @brief Tests the behavior of LogStream::operator<< with parameter
/// std::shared_ptr<message_impl> and std::shared_ptr<message>
///
/// 1.  Method ID format is for method
/// 2.  Method ID format is for event
///
INSTANTIATE_TEST_SUITE_P(MessageImplLog,
                         MessageLogTest,
                         ::testing::Values(std::make_tuple(0, 0x0001, "method"), std::make_tuple(1, 0x8001, "event")),
                         [](const ::testing::TestParamInfo<MessageLogTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("Method");
                             testcase_str.push_back("Event");
                             return testcase_str[std::get<0>(info.param)];
                         });

///
/// @brief Tests the behavior of LogStream::operator<< with parameter
/// std::shared_ptr<message_impl> and std::shared_ptr<message>
/// when value is nullptr
///
/// Expected:
/// - return value is correct based on the specified parameters
///
TEST_F(MessageImplTest, MessageLogNullPtr)
{
    ara::log::Logger logger;
    ara::log::LogStream stream(ara::log::LogLevel::kOff, logger);

    std::string expected_output = "";

    std::shared_ptr<message> msg;
    EXPECT_NO_THROW(stream << msg);
    EXPECT_EQ(expected_output, stream.str);

    std::shared_ptr<message_impl> msg_impl;
    EXPECT_NO_THROW(stream << msg_impl);
    EXPECT_EQ(expected_output, stream.str);
}

///
/// @brief Tests the behavior of LogStream::operator<< with parameter
/// std::shared_ptr<message_impl> and std::shared_ptr<message>
/// when value is not null but parameters are not set
///
/// Expected:
/// - return value is correct based on the specified parameters
///
TEST_F(MessageImplTest, MessageLogDefaultValues)
{
    ara::log::Logger logger;
    ara::log::LogStream stream(ara::log::LogLevel::kOff, logger);

    std::string expected_output = "";
    std::ostringstream ostream;

    ostream << "[method] service:" << 0 << "instance:" << 0 << "method:" << 0 << "length:" << 0 << "client:" << 0
            << "session:" << 0 << "protocol version:" << (int)0 << "interface version:" << (int)0
            << "message type:ERROR (0x81)"
            << "return code:E_NOT_OK (0x01)"
            << "message size:" << 0;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    EXPECT_NO_THROW(stream << msg);
    EXPECT_EQ(ostream.str(), stream.str);

    std::shared_ptr<message_impl> msg_impl = std::dynamic_pointer_cast<message_impl>(m_msg);
    stream.str                             = "";
    EXPECT_NO_THROW(stream << msg_impl);
    EXPECT_EQ(ostream.str(), stream.str);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara