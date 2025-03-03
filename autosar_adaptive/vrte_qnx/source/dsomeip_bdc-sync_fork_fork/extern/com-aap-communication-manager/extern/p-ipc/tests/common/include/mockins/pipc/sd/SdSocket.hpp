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

#ifndef PIPC_SD_SDSOCKET_HPP
#define PIPC_SD_SDSOCKET_HPP

#include "mocks/pipc/sd/Mock_SdSocket.hpp"

namespace pipc
{
namespace sd
{
inline namespace mockin
{
using SdSocket = mock::Mock_SdSocket;
} // namespace mockin
} // namespace sd
} // namespace pipc

#endif // PIPC_SD_SDSOCKET_HPP
