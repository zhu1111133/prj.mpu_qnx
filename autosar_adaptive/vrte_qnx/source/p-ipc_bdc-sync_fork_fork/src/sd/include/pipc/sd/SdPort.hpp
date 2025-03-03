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

#ifndef PIPC_SD_SDPORT_HPP
#define PIPC_SD_SDPORT_HPP

#include "pipc/transport/Port.hpp"

namespace pipc
{
namespace sd
{
/**
 * @brief The port used for PIPC Service Discovery.
 *
 * PIPC Service Discovery always runs over Port 0. This port is reserved and not configurable.
 */
static constexpr transport::Port SdPort = 0U;

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_SDPORT_HPP
