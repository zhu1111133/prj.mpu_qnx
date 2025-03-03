#ifndef PIPC_DAEMON_PROCSOCKETENTRY_HPP
#define PIPC_DAEMON_PROCSOCKETENTRY_HPP

#include "ProcEntryPair.hpp"
#include "pipc/pimp/Socket.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief A proc socket from the daemon perspective.
 *
 * This struct contains all information the daemon requires for
 * handling the proc sockets.
 */
struct ProcSocketEntry
{
    /** @brief Make ProcSocketRegistry a friend to enable setting access permissions. */
    friend class ProcSocketRegistry;

    /** @brief Forwarding definition from AccessControlList. */
    using Permission = utils::Permission;

    /** @brief Method to get the key for the registry. */
    const ProcEntryPair& getKey() const
    {
        return procs;
    }

    /** @brief Method to set the key for the registry. */
    void setKey(const ProcEntryPair& key)
    {
        procs = key;
    }

    /** @brief The two processes connected by the proc socket. */
    ProcEntryPair procs;
    /** @brief The proc socket. */
    network::Socket socket;
    /** @brief ID of the proc socket. */
    ProcSocketId socketId;

private:
    /**
     * @brief Set the access permissions for the proc socket.
     *
     * @remark
     * Internal method invoked by the registry, must be called only once upon creation.
     */
    bool setAccessPermission()
    {
        psx::AccessControlList acl(socket.getFd());
        // HINT:
        // Adding permission entries always returns true, no error checking required.
        static_cast<void>(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
        static_cast<void>(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone));
        static_cast<void>(acl.addPermissionEntry(ACL_OTHER, Permission::kNone));
        static_cast<void>(acl.addPermissionEntry(ACL_USER, Permission::kRead | Permission::kWrite, procs.p0->uid));
        static_cast<void>(acl.addPermissionEntry(ACL_USER, Permission::kRead | Permission::kWrite, procs.p1->uid));
        return acl.writePermissionsToFile();
        ;
    }
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCSOCKETENTRY_HPP
