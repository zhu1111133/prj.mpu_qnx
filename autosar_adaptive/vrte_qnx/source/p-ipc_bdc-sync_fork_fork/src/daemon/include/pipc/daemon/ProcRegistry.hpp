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

#ifndef PIPC_DAEMON_PROCREGISTRY_HPP
#define PIPC_DAEMON_PROCREGISTRY_HPP

#include "ProcEntry.hpp"
#include "pipc/Config.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/utils/FixedString.hpp"
#include "pipc/utils/Registry.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief Container with all processes considered for PIPC communication.
 */
class ProcRegistry
    : public utils::Registry<utils::FixedString<PIPC_MAX_PROCID_STRING_LENGTH>, ProcEntry, PIPC_MAX_DAEMON_NODES>
{
public:
    /**
     * @brief Default constructor.
     *
     * Initializes all of the SD sockets.
     */
    ProcRegistry() : Registry()
    {
        for (size_t i = 0U; i < capacity(); i++)
        {
            // HINT: Socket file names will be "pipc_sd_<nodeId>", nodeId 0 is reserved for the daemon
            static_cast<void>(entries_[i].socket.create(static_cast<network::NodeId>(i + 1U)));
            entries_[i].socket.setProcEntry(entries_[i]);
        }
    }
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCREGISTRY_HPP
