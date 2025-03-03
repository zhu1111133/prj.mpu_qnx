#ifndef PIPC_DAEMON_SDUSERENTRY_HPP
#define PIPC_DAEMON_SDUSERENTRY_HPP

#include "ProcEntry.hpp"
#include "Segment.hpp"
#include "pipc/transport/Port.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief Struct that contains User information.
 */
struct SdUserEntry
{
    /**
     * @brief Gets the key of the User entry.
     */
    const ProcEntry* getKey()
    {
        return proc;
    }

    /**
     * @brief Sets the key to the User entry.
     */
    void setKey(const ProcEntry* key)
    {
        proc = key;
    }

    /** @brief The process of the user. */
    const ProcEntry* proc;

    /** @brief Flag used to determine if the User must have its registration resolved, if the Provider becomes available. */
    bool isPending{false};
    /** @brief Flag used to determine if the User is registered or not. */
    bool isRegistered{false};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDUSERENTRY_HPP
