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

#ifndef PIPC_TRANSPORT_MESSAGE_HPP
#define PIPC_TRANSPORT_MESSAGE_HPP

#include "mocks/pipc/transport/Mock_Message.hpp"

namespace pipc
{
namespace transport
{
template<typename T>
using Datagram = mock::Mock_Datagram<T>;

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MESSAGE_HPP
