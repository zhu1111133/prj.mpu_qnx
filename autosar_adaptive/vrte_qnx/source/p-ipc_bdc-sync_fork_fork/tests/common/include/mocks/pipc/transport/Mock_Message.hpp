//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_TRANSPORT_MOCK_MESSAGE_HPP
#define PIPC_TRANSPORT_MOCK_MESSAGE_HPP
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
    using Message = protocol::mock::Mock_Message<T, static_cast<size_t>(protocol::LayerType::kTransport)>;

public:
    MOCK_CONST_METHOD0_T(payload, T&());
};

} // namespace mock
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MOCK_MESSAGE_HPP
