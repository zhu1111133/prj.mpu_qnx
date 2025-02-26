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

#ifndef PIPC_PROTOCOL_MOCK_MESSAGE_HPP
#define PIPC_PROTOCOL_MOCK_MESSAGE_HPP

#include <gmock/gmock.h>

namespace pipc
{
namespace protocol
{
namespace mock
{
template<typename TPayload, size_t NLayer, typename... TLayers>
class Mock_Message
{
public:
    MOCK_CONST_METHOD0_T(payload, TPayload&());
};

} // namespace mock
} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_MOCK_MESSAGE_HPP
