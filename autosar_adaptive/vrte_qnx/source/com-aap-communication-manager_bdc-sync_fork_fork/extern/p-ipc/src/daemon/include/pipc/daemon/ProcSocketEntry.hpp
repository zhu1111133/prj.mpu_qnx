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

#ifndef PIPC_DAEMON_PROCSOCKETENTRY_HPP
#define PIPC_DAEMON_PROCSOCKETENTRY_HPP

#include "ProcEntryPair.hpp"
#include "pipc/pimp/Socket.hpp"
#include "pipc/psx/AccessControlList.hpp"
#include "pipc/sd/ProcSocketId.hpp"
#include "pipc/utils/Expect.hpp"
#include "pipc/utils/Permission.hpp"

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
    ProcEntryPair procs{};
    /** @brief The proc socket. */
    network::Socket socket{};
    /** @brief ID of the proc socket. */
    ProcSocketId socketId{};

    /**
     * @brief Set the access permissions for the proc socket.
     *
     * @remark
     * Internal method invoked by the registry, must be called only once upon creation.
     */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_const, "acl alters the object", true_no_defect) */
    bool setAccessPermission()
    {
        psx::AccessControlList acl(socket.getFd());
        // HINT:
        // Adding permission entries always returns true, no error checking required.

        ReturnCode retCode;
        retCode = acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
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
                                         procs.p0->uid);
        if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
        {
            PIPC_LOG_ERROR() << "Permissions array is full!";
            return false;
        }
        retCode = acl.addPermissionEntry(ACL_USER,
                                         pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite),
                                         procs.p1->uid);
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
            PIPC_LOG_WARN() << "Setting acces permission for prock socket with ID: " << socketId
                            << " failed with error: " << ToString(ret) ;
            // clang-format on
        }
        return (ret == ReturnCode::kOk);
    }
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCSOCKETENTRY_HPP
