/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PSX_ACCESSCONTROLLIST_HPP
#define PIPC_PSX_ACCESSCONTROLLIST_HPP

#include "pipc/utils/Permission.hpp"
#include "pipc/utils/String.hpp"
#include "pipc/utils/Vector.hpp"

#include <cstdint>
#include <grp.h>
#include <iostream>
#include <pwd.h>
#include <sys/acl.h>

namespace pipc
{
namespace psx
{
/**
 * @brief Class used to control file permissions.
 */
class AccessControlList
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
    AccessControlList(const utils::String filePath) : filePath_(filePath)
    {
    }

    /**
     * @brief Deleted Copy constructor
     *
     * @param other
     */
    AccessControlList(const AccessControlList& other) = delete;

    /**
     * @brief Deleted Copy assignment operator
     *
     * @param other
     */
    AccessControlList& operator=(const AccessControlList& other) = delete;

    /**
     * @brief Move constructor
     *
     * @param other
     */
    AccessControlList(AccessControlList&& other)
    {
        *this = std::move(other);
    }

    /**
     * @brief Move assignment operator
     *
     * @param other
     */
    AccessControlList& operator=(AccessControlList&& other) noexcept
    {
        if (&other != this)
        {
            fileDescriptor_       = other.fileDescriptor_;
            filePath_             = std::move(other.filePath_);
            permissions_          = std::move(other.permissions_);
            other.fileDescriptor_ = -1;
        }
        return *this;
    }

    /**
     * @brief Add a new permission entry to the entry list.
     *
     * If the entry already exists, any new permissions will be appended.
     *
     * @param category @ref Category
     * @param permission @ref Permission
     * @param id uid of the SPECIFIC_USER or gid of the SPECIFIC_GROUP. In case of USER, GROUP, OTHERS the value
     * should be left as @ref StandardId
     * @param validateId Set to true if validation should be performed on the @ref id (in case of SPECIFIC_USER or
     * SPECIFIC_GROUP)
     * @return true If the permission entry was added to the entry list
     * @return false The permission entry was not added to the entry list
     */
    bool addPermissionEntry(const acl_tag_t tag,
                            const utils::Permission permission,
                            const uid_t id        = StandardId,
                            const bool validateId = false)
    {
        // Check if the tag and id is already present in the entry list
        for (auto& entry : permissions_)
        {
            if ((entry.tag == tag) && (entry.id == id))
            {
                entry.permission |= permission;
                return true;
            }
        }

        if (tag == ACL_USER || tag == ACL_GROUP)
        {
            if (validateId)
            {
                if (id == StandardId)
                {
                    std::cout << "For specific user or group, id is required!" << std::endl;
                    return false;
                }
                if (tag == ACL_USER && getpwuid(id) == nullptr)
                {
                    std::cout << "Specific user does not exist in the system!" << std::endl;
                    return false;
                }
                if (tag == ACL_GROUP && getgrgid(static_cast<gid_t>(id)) == nullptr)
                {
                    std::cout << "Specific group does not exist in the system!" << std::endl;
                    return false;
                }
            }
        }
        permissions_.push_back({tag, permission, id});
        return true;
    }

    /**
     * @brief Takes the permission entry list and adds it to the file.
     * Atleast the standard permissions(USER, GROUP, OTHERS)
     * must be added to the entry list, in order for this method to be successful.
     *
     * @return true if all permissions were added to the file.
     * @return false if error occured.
     */
    bool writePermissionsToFile()
    {
        int numberOfEntries = static_cast<int>(permissions_.size() + 1U);
        acl_t acl           = acl_init(numberOfEntries);

        PermissionEntry entry{ACL_MASK, utils::Permission::kRead | utils::Permission::kWrite, StandardId};
        if (!addAclEntry(acl, entry))
        {
            acl_free(acl);
            return false;
        }

        for (const auto& entry : permissions_)
        {
            if (!addAclEntry(acl, entry))
            {
                acl_free(acl);
                return false;
            }
        }

        bool permissionsSet = false;
        if (acl_valid(acl) == 0)
        {
            if (fileDescriptor_ != -1)
            {
                permissionsSet = (acl_set_fd(fileDescriptor_, acl) == 0);
            }
            else
            {
                permissionsSet = (acl_set_file(filePath_.c_str(), static_cast<acl_type_t>(ACL_TYPE_ACCESS), acl) == 0);
            }

            if (!permissionsSet)
            {
                std::cout << "Failed to set permissions! Errno: " << errno << std::endl;
            }
        }
        else
        {
            std::cout << "ACL is not valid! Errno: " << errno << std::endl;
        }

        acl_free(acl);

        return permissionsSet;
    }

private:
    struct PermissionEntry
    {
        acl_tag_t tag;
        utils::Permission permission;
        uid_t id;
    };

    /** @brief Add a PermissionEntry to the ACL. */
    bool addAclEntry(acl_t acl, const PermissionEntry& permissionEntry)
    {
        acl_entry_t aclEntry;
        if (acl_create_entry(&acl, &aclEntry) == -1)
        {
            std::cout << "Could not create new entry! Errno: " << errno << std::endl;
            return false;
        }

        if (acl_set_tag_type(aclEntry, permissionEntry.tag) == -1)
        {
            std::cout << "Could not set tag! Errno: " << errno << std::endl;
            return false;
        }

        // Check if we also need to pass a uid_t or gid_t.
        // HINT: uid_t and gid_t are not guaranteed to be the same type on all platforms.
        if (permissionEntry.tag == ACL_USER)
        {
            uid_t id = permissionEntry.id;
            if (acl_set_qualifier(aclEntry, &id) == -1)
            {
                std::cout << "Could not set qualifier! Errno: " << errno << std::endl;
                return false;
            }
        }
        else if (permissionEntry.tag == ACL_GROUP)
        {
            gid_t id = static_cast<gid_t>(permissionEntry.id);
            if (acl_set_qualifier(aclEntry, &id) == -1)
            {
                std::cout << "Could not set qualifier! Errno: " << errno << std::endl;
                return false;
            }
        }

        acl_permset_t permSet;
        if (acl_get_permset(aclEntry, &permSet) == -1)
        {
            std::cout << "Could not get permset! Errno: " << errno << std::endl;
            return false;
        }

        if ((permissionEntry.permission & utils::Permission::kRead) == utils::Permission::kRead)
        {
            if (!addAclPermission(permSet, static_cast<acl_perm_t>(ACL_READ)))
            {
                return false;
            }
        }

        if ((permissionEntry.permission & utils::Permission::kWrite) == utils::Permission::kWrite)
        {
            if (!addAclPermission(permSet, static_cast<acl_perm_t>(ACL_WRITE)))
            {
                return false;
            }
        }

        return true;
    }

    /** @brief Add a permission to a permission set. */
    bool addAclPermission(acl_permset_t permset, acl_perm_t perm)
    {
        if (acl_add_perm(permset, perm) == -1)
        {
            std::cout << "Could not set permision! Errno: " << errno << std::endl;
            return false;
        }
        return true;
    }

    /** @brief The file descriptor, if the object was constructed using a fd. */
    int32_t fileDescriptor_{-1};
    /** @brief The file path, if the object was constructed using a string. */
    utils::String filePath_;
    /** @brief List of all permissions. */
    utils::Vector<PermissionEntry> permissions_;
};

} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_ACCESSCONTROLLIST_HPP
