//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_DAEMON_PROCSOCKETREGISTRY_HPP
#define PIPC_DAEMON_PROCSOCKETREGISTRY_HPP

#include "ProcEntryPair.hpp"
#include "ProcSocketEntry.hpp"
#include "pipc/Config.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/psx/Psx.hpp"
#include "pipc/utils/ErrorHandler.hpp"
#include "pipc/utils/Registry.hpp"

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
        // Check that RLIMIT_NOFILE is big enough to create all proc sockets and if is not, increase it
        rlimit maxFile{};
        if (psx::getrlimit(RLIMIT_NOFILE, &maxFile) == -1)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix, "Could not retrieve getrlimit");
            return;
        }

        if (maxFile.rlim_cur < PIPC_MAX_DAEMON_FILE_RLIMIT)
        {
            int status = 0;
            if (maxFile.rlim_max < PIPC_MAX_DAEMON_FILE_RLIMIT)
            {
                // both soft limit and hard limit needs to be increased
                const rlimit newMaxFile = {PIPC_MAX_DAEMON_FILE_RLIMIT, PIPC_MAX_DAEMON_FILE_RLIMIT};
                status                  = psx::setrlimit(RLIMIT_NOFILE, &newMaxFile);
            }
            else
            {
                // hard limit is big enough, increase only the soft limit
                const rlimit newMaxFile = {PIPC_MAX_DAEMON_FILE_RLIMIT, maxFile.rlim_max};
                status                  = psx::setrlimit(RLIMIT_NOFILE, &newMaxFile);
            }
            if (status != 0)
            {
                utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix, "Couldn't apply setrlimit");
                return;
            }
        }

        // Initialize all of the proc sockets
        // ShMem files will be named "pipc_proc_<i>"
        char path[sizeof(PIPC_PREFIX_PROC_SOCKETS) + 5UL];
        static_cast<void>(strcpy(path, PIPC_PREFIX_PROC_SOCKETS));
        for (ProcSocketId i = 0U; i < capacity(); i++)
        {
            static_cast<void>(sprintf(&path[sizeof(PIPC_PREFIX_PROC_SOCKETS) - 1UL], "%u", static_cast<uint32_t>(i)));
            // clang-format off
            /* RULECHECKER_comment(2, 1, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
            // clang-format on
            static_cast<void>(
                entries_[static_cast<std::size_t>(i)].socket.create(path, static_cast<mode_t>(S_IRUSR | S_IWUSR)));
            entries_[static_cast<std::size_t>(i)].socketId = i;
        }
    }

    /** @brief Get an entry with the specified key from the registry.
     *
     * Extension of the base method to set the access permissions of the proc socket
     * upon creation.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    ProcSocketEntry* get(const ProcEntryPair& key)
    {
        bool created;
        auto entry = BaseClass::get(key, created);
        if (created)
        {
            if (!entry->setAccessPermission())
            {
                entry = nullptr;
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_WARN() << "ProcSocketEntry: Couldn't set access permission for Proc Socket." ;
                // clang-format on
            }
        }
        return entry;
    }
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCSOCKETREGISTRY_HPP
