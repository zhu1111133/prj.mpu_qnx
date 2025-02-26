/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_TRANSPORT_MOCK_MESSAGE_HPP
#define PIPC_TRANSPORT_MOCK_MESSAGE_HPP
// #include "mocks/pipc/protocol/Mock_Message.hpp"
#include "mocks/pipc/protocol/Mock_Message.hpp"
#include "pipc/protocol/Layer.hpp"

#include <gmock/gmock-function-mocker.h>
#include <gmock/gmock.h>

namespace pipc
{
namespace transport
{
namespace mock
{
template<typename T>
class Mock_Datagram
{
    using Message = protocol::mock::Mock_Message<T, protocol::kTransport>;

public:
    MOCK_CONST_METHOD0_T(payload, T&());
};

} // namespace mock
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MOCK_MESSAGE_HPP
