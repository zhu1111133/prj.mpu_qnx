//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      Socket.hpp
/// @brief     This files replaces real implmentation of Socket with a mock.
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#ifndef PIPC_SA_PIMP_SOCKET_HPP
#define PIPC_SA_PIMP_SOCKET_HPP

#include "mocks/Mock_Socket.hpp"
#include "pipc_sa/pimp/ConnectionMode.hpp"

namespace pipc_sa
{
namespace pimp
{
inline namespace mockin
{
template<size_t MaxPayload, size_t N, bool b>
using Socket = mock::internal::Mock_Socket<MaxPayload, N, b>;
} // namespace mockin
} // namespace pimp
} // namespace pipc_sa

#endif // PIPC_SA_PIMP_SOCKET_HPP
