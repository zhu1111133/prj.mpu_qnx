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

#ifndef PIPC_SA_PSX_ACCESSCONTROLLIST_HPP
#define PIPC_SA_PSX_ACCESSCONTROLLIST_HPP

#include "Psx.hpp"
#include "Psx_Acl.hpp"
#include "pipc_sa/Config.hpp"
#include "pipc_sa/utils/ErrnoToReturnCode.hpp"
#include "pipc_sa/utils/FixedString.hpp"
#include "pipc_sa/utils/Permission.hpp"
#include "pipc_sa/utils/StringView.hpp"
#include "pipc_sa/utils/Vector.hpp"

#include <array>
#include <cstdint>

namespace pipc_sa
{
namespace psx
{
/**
 * @brief Class used to control file permissions.
 */
class AccessControlList final
{
public:
    /**
     * @brief Id used for Standard Categories (USER, GROUP, OTHERS).
     */
    static constexpr uid_t StandardId = static_cast<uid_t>(0xFFFFFFFF);

    /**
     * @brief Construct a new Access Control List object using a file descriptor.
     *
     * @param fileDescriptor File descriptor. The descriptor should be opened with Read/Write permissions.
     */
    AccessControlList(const int32_t fileDescriptor) : fileDescriptor_(fileDescriptor)
    {
    }

    /**
     * @brief Construct a new Access Control List object using a file path.
     *
     * @param filePath Path of the file. The file should have Read/Write permissions.
     */
    // coverity[autosar_cpp14_a15_5_2_violation] See DD_PIPC_SA_UTILS_FIXED_INSUFFICIENT_CAPACITY.
    AccessControlList(utils::StringView filePath) : filePath_(filePath)
    {
    }

    /**
     * @brief Explicit destructor to comply to rule of five.
     */
    ~AccessControlList() = default;

    /**
     * @brief Deleted Copy constructor
     */
    AccessControlList(const AccessControlList& other) = delete;

    /**
     * @brief Deleted Copy assignment operator
     */
    AccessControlList& operator=(const AccessControlList& other) = delete;

    /**
     * @brief Move constructor
     */
    AccessControlList(AccessControlList&& other) noexcept
    {
        *this = std::move(other);
    }

    /**
     * @brief Move assignment operator
     */
    AccessControlList& operator=(AccessControlList&& other) noexcept
    {
        if (&other != this)
        {
            fileDescriptor_       = other.fileDescriptor_;
            filePath_             = other.filePath_;
            permissions_          = std::move(other.permissions_);
            other.fileDescriptor_ = -1;
        }
        return *this;
    }

    /**
     * @brief Override the existing file descriptor.
     */
    void setFd(int32_t fileDescriptor) noexcept
    {
        fileDescriptor_ = fileDescriptor;
    }

    /**
     * @brief Add a new permission entry to the entry list.
     *
     * If the entry already exists, any new permissions will be appended.
     *
     * @param tag Entry tag
     * @param permission  Permission
     * @param id uid of the SPECIFIC_USER or gid of the SPECIFIC_GROUP. In case of USER, GROUP, OTHERS the value
     * should be left as @ref StandardId
     * @param validateId Set to true if validation should be performed on the id (in case of SPECIFIC_USER or
     * SPECIFIC_GROUP)
     * @return kOk If the permission entry was added to the entry list
     * @return errorCode The id validation was performed( validateId == true ) and was not successful
     */
    // clang-format off
    // RULECHECKER_comment(2, 4, check_max_parameters, "Function addPermissionEntry exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    ReturnCode addPermissionEntry(const acl_tag_t tag,
                                  const utils::Permission permission,
                                  const uid_t id        = StandardId,
                                  const bool validateId = false) noexcept
    {
        // Check if the tag and id is already present in the entry list
        for (uint8_t i{0U}; i < entriesCounter_; ++i)
        {
            if ((permissions_[i].tag == tag) && (permissions_[i].id == id))
            {
                if (utils::bitwise_and(permissions_[i].permission, permission) == permission)
                {
                    return ReturnCode::kPermissionAlreadyAdded;
                }
                permissions_[i].permission = utils::bitwise_or_assign(permissions_[i].permission, permission);
                return ReturnCode::kOk;
            }
        }

        if (validateId)
        {
            if ((tag == ACL_USER) || (tag == ACL_GROUP))
            {
                if (id == StandardId)
                {
                    return ReturnCode::kInvalidInput;
                }
                errno = 0;
                if ((tag == ACL_USER) && (psx::getpwuid(id) == nullptr))
                {
                    if (psx::get_errno() > 0)
                    {
                        return utils::ErrnoToReturnCode(psx::get_errno());
                    }
                    return ReturnCode::kInvalidInput;
                }
                if ((tag == ACL_GROUP) && (psx::getgrgid(static_cast<gid_t>(id))) == nullptr)
                {
                    if (psx::get_errno() > 0)
                    {
                        return utils::ErrnoToReturnCode(psx::get_errno());
                    }
                    return ReturnCode::kInvalidInput;
                }
            }
        }

        if (entriesCounter_ != PIPC_SA_MAX_PERMISSION_ENTRIES)
        {
            permissions_[entriesCounter_].id         = id;
            permissions_[entriesCounter_].tag        = tag;
            permissions_[entriesCounter_].permission = permission;
            entriesCounter_++;

            return ReturnCode::kOk;
        }
        else
        {
            return ReturnCode::kPermissionArrayOverflow;
        }
    }

    /**
     * @brief Takes the permission entry list and adds it to the file.
     * Atleast the standard permissions(USER, GROUP, OTHERS)
     * must be added to the entry list, in order for this method to be successful.
     *
     * @return kOk if all permissions were added to the file.
     * @return posix error translated to the corresponding ReturnCode if error occured.
     */
    ReturnCode writePermissionsToFile() noexcept
    {
        // coverity[autosar_cpp14_a4_7_1_violation] This static_cast should not cause any data loss because there is the limit of memory allocation.
        int numberOfEntries = static_cast<int>(static_cast<int>(entriesCounter_) + 1);
        acl_t acl           = psx::acl_init(numberOfEntries);

        PermissionEntry entry{ACL_MASK,
                              utils::bitwise_or(utils::Permission::kRead, utils::Permission::kWrite),
                              StandardId};
        auto ret = addAclEntry(acl, entry);
        if (ret != ReturnCode::kOk)
        {
            // The return value is no longer taken into account, acl only becomes invalid if the system no longer has a memory.
            static_cast<void>(psx::acl_free(acl));
            return ret;
        }

        for (uint8_t i{0U}; i < entriesCounter_; ++i)
        {
            auto rv = addAclEntry(acl, permissions_[i]);
            if (rv != ReturnCode::kOk)
            {
                // The return value is no longer taken into account, acl only becomes invalid if the system no longer
                // has a memory.
                static_cast<void>(psx::acl_free(acl));
                return rv;
            }
        }

        if (psx::acl_valid(acl) == 0)
        {
            bool permissionsSet = false;
            if (fileDescriptor_ != -1)
            {
                permissionsSet = (psx::acl_set_fd(fileDescriptor_, acl) == 0);
            }
            else
            {
                permissionsSet = (psx::acl_set_file(filePath_.data(), static_cast<acl_type_t>(ACL_TYPE_ACCESS), acl)
                                  == 0);
            }

            if (!permissionsSet)
            {
                // The return value is no longer taken into account, acl only becomes invalid if the system no longer
                // has a memory.
                static_cast<void>(psx::acl_free(acl));
                return utils::ErrnoToReturnCode(psx::get_errno());
            }
        }
        else
        {
            // The return value is no longer taken into account, acl only becomes invalid if the system no longer has a memory.
            static_cast<void>(psx::acl_free(acl));
            return utils::ErrnoToReturnCode(psx::get_errno());
        }

        // The return value is no longer taken into account, acl only becomes invalid if the system no longer has a memory.
        static_cast<void>(psx::acl_free(acl));

        return ReturnCode::kOk;
    }

    /**
     * @brief Clear permission list.
     *
     * Note: This will not change the permission of current file.
     *
     */
    void resetPermissions() noexcept
    {
        entriesCounter_ = 0U;
    }

private:
    struct PermissionEntry
    {
        acl_tag_t tag{static_cast<acl_tag_t>(0U)};
        utils::Permission permission{utils::Permission::kNone};
        uid_t id{static_cast<uid_t>(0U)};
    };

    /** @brief Add a PermissionEntry to the ACL. */
    static ReturnCode addAclEntry(acl_t acl, PermissionEntry permissionEntry)
    {
        acl_entry_t aclEntry;
        if (psx::acl_create_entry(&acl, &aclEntry) == -1)
        {
            return utils::ErrnoToReturnCode(psx::get_errno());
        }

        if (psx::acl_set_tag_type(aclEntry, permissionEntry.tag) == -1)
        {
            return utils::ErrnoToReturnCode(psx::get_errno());
        }

        // Check if we also need to pass a uid_t or gid_t.
        // HINT: uid_t and gid_t are not guaranteed to be the same type on all platforms.
        if (permissionEntry.tag == ACL_USER)
        {
            uid_t id = permissionEntry.id;
            if (psx::acl_set_qualifier(aclEntry, &id) == -1)
            {
                return utils::ErrnoToReturnCode(psx::get_errno());
            }
        }
        else if (permissionEntry.tag == ACL_GROUP)
        {
            gid_t id = static_cast<gid_t>(permissionEntry.id);
            if (psx::acl_set_qualifier(aclEntry, &id) == -1)
            {
                return utils::ErrnoToReturnCode(psx::get_errno());
            }
        }

        acl_permset_t permSet;
        if (psx::acl_get_permset(aclEntry, &permSet) == -1)
        {
            return utils::ErrnoToReturnCode(psx::get_errno());
        }

        if ((utils::bitwise_and(permissionEntry.permission, utils::Permission::kRead)) == utils::Permission::kRead)
        {
            auto ret = addAclPermission(permSet, static_cast<acl_perm_t>(ACL_READ));
            if (ret != ReturnCode::kOk)
            {
                return ret;
            }
        }

        if (utils::bitwise_and(permissionEntry.permission, utils::Permission::kWrite) == utils::Permission::kWrite)
        {
            auto ret = addAclPermission(permSet, static_cast<acl_perm_t>(ACL_WRITE));
            if (ret != ReturnCode::kOk)
            {
                return ret;
            }
        }

        return ReturnCode::kOk;
    }

    /** @brief Add a permission to a permission set. */
    static ReturnCode addAclPermission(acl_permset_t permset, acl_perm_t perm)
    {
        if (psx::acl_add_perm(permset, perm) == -1)
        {
            return utils::ErrnoToReturnCode(psx::get_errno());
        }
        return ReturnCode::kOk;
    }

    /** @brief The file descriptor, if the object was constructed using a fd. */
    int32_t fileDescriptor_{-1};
    /** @brief The file path, if the object was constructed using a string. */
    utils::FixedString<255U> filePath_{};
    /** @brief List of all permissions. */
    std::array<PermissionEntry, PIPC_SA_MAX_PERMISSION_ENTRIES> permissions_{};
    /** @brief Counter of available entries in permissions_ array. */
    uint8_t entriesCounter_{0U};
};

} // namespace psx
} // namespace pipc_sa

#endif // PIPC_SA_PSX_ACCESSCONTROLLIST_HPP
