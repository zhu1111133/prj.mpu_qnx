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

#ifndef PIPC_NETWORK_SOCKET_HPP
#define PIPC_NETWORK_SOCKET_HPP

#include "mocks/pipc/network/Mock_TISocket.hpp"
#include "pipc/Config.hpp"
#include "pipc/pimp/ConnectionMode.hpp"

namespace pipc
{
namespace network
{
inline namespace mockin
{
using Socket = testing::NiceMock<mock::Mock_TISocket>;
} // namespace mockin
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_SOCKET_HPP
