#ifndef PIPC_DAEMON_PROCREGISTRY_HPP
#define PIPC_DAEMON_PROCREGISTRY_HPP

#include "ProcEntry.hpp"
#include "pipc/Config.hpp"
#include "pipc/utils/Registry.hpp"
#include "pipc/utils/StringView.hpp"

#include <string.h>

namespace pipc
{
namespace daemon
{
/**
 * @brief Container with all processes considered for PIPC communication.
 */
class ProcRegistry : public utils::Registry<utils::StringView, ProcEntry, PIPC_MAX_NODES>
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
            entries_[i].socket.create(static_cast<network::NodeId>(i + 1U));
            entries_[i].socket.setProcEntry(entries_[i]);
        }
    }
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCREGISTRY_HPP
