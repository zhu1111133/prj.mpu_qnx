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

#ifndef PIPC_DAEMON_SD_REGISTRY_HPP
#define PIPC_DAEMON_SD_REGISTRY_HPP

#include "SdEntry.hpp"
#include "pipc/Config.hpp"
#include "pipc/utils/Registry.hpp"

#include <array>

namespace pipc
{
namespace daemon
{
/**
 * @brief Container with all services considered for PIPC communication.
 *
 * @todo
 * A sorted container would be nice in the future, could speed up searching a little bit.
 */
using SdRegistry = utils::Registry<session::ProviderId, SdEntry, PIPC_DAEMON_MAX_SERVICE_COMPONENTS>;

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SD_REGISTRY_HPP
