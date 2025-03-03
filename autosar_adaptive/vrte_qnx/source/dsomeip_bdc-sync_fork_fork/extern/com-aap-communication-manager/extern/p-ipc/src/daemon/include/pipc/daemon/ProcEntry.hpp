//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_DAEMON_PROCENTRY_HPP
#define PIPC_DAEMON_PROCENTRY_HPP

#include "SdSocket.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/psx/AccessControlList.hpp"
#include "pipc/sd/ClientMsg.hpp"
#include "pipc/sd/ProcSocketId.hpp"
#include "pipc/transport/Runtime.hpp"
#include "pipc/utils/Expect.hpp"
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
        : listener(socket, transport::Runtime::GetDispatcher()),
          uid(static_cast<uid_t>(-1)),
          pid(-1),
          state(State::kTerminated),
          threadPoolSize(static_cast<uint8_t>(PIPC_MAX_PROC_CONNECTIONS)),
          threadsCounter(0U)
    {
    }

    /** @brief Method to get the key for the registry. */
    const utils::FixedString<PIPC_MAX_PROCID_STRING_LENGTH>& getKey() const
    {
        return name;
    }

    /** @brief Method to set the key for the registry. */

    void setKey(const utils::FixedString<PIPC_MAX_PROCID_STRING_LENGTH> key)
    {
        setKey(static_cast<pipc::utils::StringView>(key));
    }

    void setKey(const utils::StringView key)
    {
        pipc::utils::FixedString<PIPC_MAX_PROCID_STRING_LENGTH> temp{key.data()};
        name = temp;
    }

    /**
     * @brief Method to set the size of the threadpool.
     */
    void setThreadPoolSize(const uint8_t poolSize)
    {
        threadPoolSize = poolSize;
    }

    /**
     * @brief Method to check if the process has threads available in the threadpool.
     */
    bool hasConnectionThreadAvailable() const
    {
        return (threadsCounter < threadPoolSize);
    }

    /**
     * @brief Set the access permission to the SD socket.
     *
     * @param uid The UID of the process
     * @param firstSetting Set to true in case the access permission is set for the first time, false otherwise
     *
     * This function checks whether the given UID can be set and takes care of
     * the required ACL operation.
     * In case the access permission is not set the first time and the UID is different,
     * it will not enable the access permission and return false.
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

            ReturnCode retCode;
            retCode = acl.addPermissionEntry(ACL_USER_OBJ,
                                             pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
            if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
            {
                PIPC_LOG_ERROR() << "Permissions array is full!";
                return false;
            }
            retCode = acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone);
            if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
            {
                PIPC_LOG_ERROR() << "Permissions array is full!";
                return false;
            }
            retCode = acl.addPermissionEntry(ACL_OTHER, Permission::kNone);
            if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
            {
                PIPC_LOG_ERROR() << "Permissions array is full!";
                return false;
            }
            retCode = acl.addPermissionEntry(ACL_USER,
                                             pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite),
                                             uid);
            if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
            {
                PIPC_LOG_ERROR() << "Permissions array is full!";
                return false;
            }

            auto ret = acl.writePermissionsToFile();
            if (ret != ReturnCode::kOk)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_WARN() << "Setting access permission for UID: " << uid
                                << " failed with error: " << ToString(ret) ;
                // clang-format on
                return false;
            }
        }
        return success;
    }

    /** @brief Process name (also the UUID). */
    utils::FixedString<PIPC_MAX_PROCID_STRING_LENGTH> name{};
    /**
     * @brief The sd socket used by the daemon to communicate with the process.
     */
    mutable SdSocket socket{};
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
    /** @brief Size of the connection thread pool. */
    uint8_t threadPoolSize;
    /** @brief Number of active connection threads. */
    mutable uint8_t threadsCounter;
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCENTRY_HPP
