/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SOMEIP_MESSAGE_IMPL_HPP
#define SOMEIP_MESSAGE_IMPL_HPP

#include "com-someip/message.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class Mock_message : public message
{
public:
    // mock methods for message class
    MOCK_METHOD1(set_serializer, void(e_serializer serializer));
    MOCK_METHOD1(set_service_id, void(service_t svc_id));
    MOCK_METHOD1(set_instance_id, void(instance_id_t inst_id));
    MOCK_METHOD1(set_method_id, void(method_t method_id));
    MOCK_METHOD1(set_event_id, void(event_id_t event_id));
    MOCK_METHOD1(set_length, void(length_t len));
    MOCK_METHOD1(set_client_id, void(client_t client_id));
    MOCK_METHOD1(set_session_id, void(session_id_t session_id));
    MOCK_METHOD1(set_request_id, void(request_id_t request_id));
    MOCK_METHOD1(set_protocol_version, void(protocol_ver_t protocol_version));
    MOCK_METHOD1(set_interface_version, void(interface_ver_t if_version));
    MOCK_METHOD1(set_return_code, void(e_return_code return_code));
    MOCK_METHOD1(set_message, void(ara::core::Vector<uint8_t>&& payload));
    MOCK_METHOD1(set_message_type, void(e_message_type message_type));
    MOCK_METHOD0(get_service_id, service_t());
    MOCK_METHOD0(get_instance_id, instance_id_t());
    MOCK_METHOD0(get_method_id, method_t());
    MOCK_METHOD0(get_event_id, event_id_t());
    MOCK_METHOD0(get_length, length_t());
    MOCK_METHOD0(get_client_id, client_t());
    MOCK_METHOD0(get_session_id, session_id_t());
    MOCK_METHOD0(get_request_id, request_id_t());
    MOCK_METHOD0(get_protocol_version, protocol_ver_t());
    MOCK_METHOD0(get_interface_version, interface_ver_t());
    MOCK_METHOD0(get_return_code, e_return_code());
    MOCK_METHOD0(get_message, ara::core::Vector<uint8_t>());
    MOCK_METHOD0(get_message_type, e_message_type());
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_MESSAGE_IMPL_HPP
