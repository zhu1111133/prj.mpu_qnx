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

#ifndef PIPC_NETWORK_LISTENER_HPP
#define PIPC_NETWORK_LISTENER_HPP

#include "mocks/pipc/network/Mock_Listener.hpp"

namespace pipc
{
namespace network
{
inline namespace mockin
{
template<typename TReceiver, typename TSocket = void>
using Listener = mock::Mock_Listener<TReceiver, TSocket>;

} // namespace mockin
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_LISTENER_HPP
