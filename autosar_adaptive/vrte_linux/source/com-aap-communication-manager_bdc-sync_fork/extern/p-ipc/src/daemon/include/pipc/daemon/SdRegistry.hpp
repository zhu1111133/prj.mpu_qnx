#ifndef PIPC_DAEMON_SD_REGISTRY_HPP
#define PIPC_DAEMON_SD_REGISTRY_HPP

#include "SdEntry.hpp"
#include "pipc/Config.hpp"
#include "pipc/utils/Registry.hpp"

#include <array>
#include <string.h>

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
