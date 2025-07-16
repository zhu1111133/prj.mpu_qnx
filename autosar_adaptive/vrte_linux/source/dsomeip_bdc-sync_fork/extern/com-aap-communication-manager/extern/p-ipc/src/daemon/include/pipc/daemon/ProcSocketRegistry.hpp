#ifndef PIPC_DAEMON_PROCSOCKETREGISTRY_HPP
#define PIPC_DAEMON_PROCSOCKETREGISTRY_HPP

#include "ProcEntryPair.hpp"
#include "ProcSocketEntry.hpp"
#include "pipc/Config.hpp"
#include "pipc/utils/Registry.hpp"

#include <string.h>

namespace pipc
{
namespace daemon
{
/**
 * @brief Container with all proc sockets considered for PIPC communication.
 */
class ProcSocketRegistry : public utils::Registry<ProcEntryPair, ProcSocketEntry, PIPC_MAX_PROC_SOCKETS>
{
private:
    using BaseClass = utils::Registry<ProcEntryPair, ProcSocketEntry, PIPC_MAX_PROC_SOCKETS>;

public:
    /**
     * @brief Default constructor.
     *
     * Initializes all of the proc sockets.
     */
    ProcSocketRegistry() : Registry()
    {
        // Initialize all of the proc sockets
        // ShMem files will be named "pipc_proc_<i>"
        char path[sizeof(PIPC_PREFIX_PROC_SOCKETS) + 5UL];
        strcpy(path, PIPC_PREFIX_PROC_SOCKETS);
        for (ProcSocketId i = 0U; i < capacity(); i++)
        {
            sprintf(&path[sizeof(PIPC_PREFIX_PROC_SOCKETS) - 1UL], "%u", static_cast<uint32_t>(i));
            /* RULECHECKER_comment(1, 1, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
            entries_[i].socket.create(path, static_cast<mode_t>(S_IRUSR | S_IWUSR));
            entries_[i].socketId = i;
        }
    }

    /** @brief Get an entry with the specified key from the registry.
     *
     * Extension of the base method to set the access permissions of the proc socket
     * upon creation.
     */
    ProcSocketEntry* get(const ProcEntryPair& key)
    {
        bool created;
        auto entry = BaseClass::get(key, created);
        if (created)
        {
            if (!entry->setAccessPermission())
            {
                entry = nullptr;
                std::cout << "ProcSocketEntry: Couldn't set access permission for Proc Socket." << std::endl;
            }
        }
        return entry;
    }
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCSOCKETREGISTRY_HPP
