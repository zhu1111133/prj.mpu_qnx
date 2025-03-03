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

#ifndef PIPC_DAEMON_SEGMENT_HPP
#define PIPC_DAEMON_SEGMENT_HPP

#include "pipc/Config.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/psx/AccessControlList.hpp"
#include "pipc/shmem/File.hpp"
#include "pipc/utils/Expect.hpp"
#include "pipc/utils/Registry.hpp"
#include "pipc/utils/StringView.hpp"

#include <unistd.h>

namespace pipc
{
namespace daemon
{
/** @brief Value of invalid segment index. */
static constexpr uint16_t InvalidSegmentIdx{static_cast<uint16_t>(0xFFFFU)};

/**
 * @brief A segment from the daemon perspective.
 *
 * This struct contains all information the daemon requires to
 * handle a segment (name, uids etc.).
 */
class Segment
{
public:
    /** @brief Forwarding definition from AccessControlList. */
    using Permission = utils::Permission;

    /** @brief Default constructor. */
    Segment() : acl_(-1), hasValue_(false)
    {
    }

    /** @brief Get the segment size. */
    size_t getSize() const
    {
        return file_.getSize();
    }

    /** @brief Get the segment path. */
    utils::StringView getPath() const
    {
        return file_.getPath();
    }

    /**
     * @brief Create a segment for the given path and size.
     *
     * Creates a file for the given path and truncates it to size.
     *
     * @return true if the creation was successful, false otherwise
     *
     * @remark
     * Due to security reasons, the file is created with flag O_EXCL
     * to make sure that no malicious process has already created & gained access to it.
     */
    bool create(utils::StringView path, size_t size)
    {
        if (hasValue_)
        {
            return false;
        }

        hasValue_ = file_.create(path, 0700U, size, true);
        if (hasValue_)
        {
            ReturnCode retCode;
            acl_.setFd(file_.getFd());
            retCode = acl_.addPermissionEntry(ACL_USER_OBJ, utils::bitwise_or(Permission::kRead, Permission::kWrite));
            if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
            {
                PIPC_LOG_ERROR() << "Permissions array is full!";
                return false;
            }
            retCode = acl_.addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone);
            if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
            {
                PIPC_LOG_ERROR() << "Permissions array is full!";
                return false;
            }
            retCode = acl_.addPermissionEntry(ACL_OTHER, Permission::kNone);
            if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
            {
                PIPC_LOG_ERROR() << "Permissions array is full!";
                return false;
            }
        }
        return hasValue_;
    }

    /**
     * @brief Report if the segment is initialized with a value.
     */
    bool hasValue() const
    {
        return hasValue_;
    }

    /**
     * @brief Add permission entry to be considered for the segment.
     *
     */
    bool addPermissionEntry(uid_t uid, Permission permission)
    {
        auto retCode = acl_.addPermissionEntry(ACL_USER, permission, uid);
        if (retCode == ReturnCode::kOk)
        {
            return acl_.writePermissionsToFile() == ReturnCode::kOk;
        }
        if (EXPECT_UNLIKELY(retCode == ReturnCode::kPermissionArrayOverflow))
        {
            PIPC_LOG_ERROR() << "Permissions array is full!";
            return false;
        }
        return retCode == ReturnCode::kPermissionAlreadyAdded;
    }

    /**
     * @brief unlink the File.
     *
     * @return true if successful, false if closing or unlinking failed - errno will store the error.
     */
    void closeAndUnlink()
    {
        hasValue_ = false;
        acl_.resetPermissions();
        static_cast<void>(file_.close());
        static_cast<void>(file_.unlink());
    }

private:
    /** @brief The file associated with the Segment. */
    shmem::File file_{};

    /** @brief AccessControlList that will be applied to file. */
    psx::AccessControlList acl_;

    /**
     * @brief Flag to check whether the segment contains a value
     *
     * @todo
     * This is what std::optional from C++17 is usually for.
     * Find a good custom implementation for that later, see thoughts in utils/Optional.hpp.
     */
    bool hasValue_;
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SEGMENT_HPP
