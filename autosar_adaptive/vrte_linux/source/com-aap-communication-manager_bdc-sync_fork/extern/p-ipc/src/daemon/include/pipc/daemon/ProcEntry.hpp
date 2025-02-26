#ifndef PIPC_DAEMON_PROCENTRY_HPP
#define PIPC_DAEMON_PROCENTRY_HPP

#include "SdSocket.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/sd/ClientMsg.hpp"
#include "pipc/sd/ProcSocketId.hpp"
#include "pipc/transport/Runtime.hpp"
#include "pipc/psx/AccessControlList.hpp"
#include "pipc/utils/FixedString.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief A Process from the daemon perspective.
 *
 * This struct contains all information the daemon requires to
 * handle a process, e.g. name, uid etc.
 */
struct ProcEntry
{
    /** @brief Forwarding definition from AccessControlList. */
    using Permission = utils::Permission;

    /** @brief State definition. */
    enum class State : uint8_t
    {
        kTerminated = 0,
        kRunning
    };

    /** @brief Default constructor. */
    ProcEntry()
        : name(),
          socket(),
          listener(socket, transport::Runtime::GetDispatcher()),
          uid(static_cast<uid_t>(-1)),
          pid(-1),
          state(State::kTerminated)
    {
    }

    /** @brief Method to get the key for the registry. */
    const utils::FixedString<128U>& getKey() const
    {
        return name;
    }

    /** @brief Method to set the ykey for the registry. */
    void setKey(const utils::FixedString<128U>& key)
    {
        name = key;
    }

    /**
     * @brief Set the access permission to the SD socket.
     *
     * This function checks whether the given UID can be set and takes care of
     * the required ACL operation.
     * In case the access permission is not set the first time and the UID is different,
     * it will not enable the access permission.
     * In case the access permission is already set correctly, the function returns true.
     *
     * @return True if the access permission is configured successfully, false otherwise.
     */
    bool setAccessPermission(uid_t uid, bool firstSetting)
    {
        bool success = (firstSetting || (this->uid == uid));
        if (firstSetting)
        {
            this->uid = uid;
            psx::AccessControlList acl(socket.getFd());
            static_cast<void>(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
            static_cast<void>(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone));
            static_cast<void>(acl.addPermissionEntry(ACL_OTHER, Permission::kNone));
            static_cast<void>(acl.addPermissionEntry(ACL_USER, Permission::kRead | Permission::kWrite, uid));
            static_cast<void>(acl.writePermissionsToFile());
        }
        return success;
    }

    /** @brief Process name (also the UUID). */
    utils::FixedString<128U> name;
    /**
     * @brief The sd socket used by the daemon to communicate with the process.
     */
    mutable SdSocket socket;
    /** @brief Listener on daemon socket */
    network::Listener<transport::MsgDispatcher> listener;
    /** @brief The uid, required to manage access permissions. */
    uid_t uid;
    /**
     * @brief The handle provided by proc_reg, required to map the proc to shutdown callbacks.
     */
    int pid;
    /** @brief State to manage process restarts and fault recovery. */
    State state;
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCENTRY_HPP
