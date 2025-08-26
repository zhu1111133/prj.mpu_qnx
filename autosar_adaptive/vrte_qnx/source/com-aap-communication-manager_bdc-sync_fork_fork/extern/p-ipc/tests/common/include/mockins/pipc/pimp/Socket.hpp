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

#ifndef PIPC_PIMP_SOCKET_HPP
#define PIPC_PIMP_SOCKET_HPP

#include "mocks/pipc/pimp/Mock_Socket.hpp"
#include "pipc/pimp/ConnectionMode.hpp"

namespace pipc
{
namespace pimp
{
inline namespace mockin
{
template<size_t MaxPayload, size_t N, bool HasNotifier>
using Socket = mock::internal::Mock_Socket<MaxPayload, N, HasNotifier>;
} // namespace mockin
} // namespace pimp
} // namespace pipc

#endif // PIPC_PIMP_SOCKET_HPP
