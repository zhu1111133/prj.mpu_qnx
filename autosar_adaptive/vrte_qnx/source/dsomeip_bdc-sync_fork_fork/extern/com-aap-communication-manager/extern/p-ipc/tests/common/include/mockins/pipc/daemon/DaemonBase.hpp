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

#ifndef PIPC_DAEMON_DAEMONBASE_HPP
#define PIPC_DAEMON_DAEMONBASE_HPP

#include "mocks/pipc/daemon/Mock_DaemonBase.hpp"

namespace pipc
{
namespace daemon
{
inline namespace mockin
{
using DaemonBase = pipc::daemon::mock::Mock_DaemonBase;
} // namespace mockin
} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_DAEMONBASE_HPP
