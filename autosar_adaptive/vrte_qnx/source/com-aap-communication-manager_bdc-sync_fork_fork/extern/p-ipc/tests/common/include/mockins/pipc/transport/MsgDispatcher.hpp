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

#ifndef PIPC_TRANSPORT_MSGDISPATCHER_HPP
#define PIPC_TRANSPORT_MSGDISPATCHER_HPP

#include "mocks/pipc/transport/Mock_MsgDispatcher.hpp"

namespace pipc
{
namespace transport
{
inline namespace mockin
{
using MsgDispatcher = mock::Mock_MsgDispatcher;

}
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MSGDISPATCHER_HPP
