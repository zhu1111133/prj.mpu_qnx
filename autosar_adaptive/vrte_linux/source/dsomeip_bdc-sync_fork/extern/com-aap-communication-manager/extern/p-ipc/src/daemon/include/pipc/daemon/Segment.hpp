/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_DAEMON_SEGMENT_HPP
#define PIPC_DAEMON_SEGMENT_HPP

#include "pipc/Config.hpp"
#include "pipc/shmem/File.hpp"
#include "pipc/psx/AccessControlList.hpp"
#include "pipc/utils/FixedString.hpp"
#include "pipc/utils/Registry.hpp"

#include <unistd.h>

namespace pipc
{
namespace daemon
{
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
    Segment() : file_(), permissions_(), hasValue_(false)
    {
    }

    /** @brief Get the segment size. */
    size_t getSize()
    {
        return file_.getSize();
    }

    /**
     * @brief Create a segment for the given path and size.
     *
     * Creates a file for the given path and truncates it to size.
     *
     * @return true if the creation was successful or if the file was created previously with the same size, false otherwise
     *
     * @remark
     * Due to security reasons, the file is created with flag O_EXCL
     * to make sure that no malicious process has already created & gained access to it.
     */
    bool create(const utils::String& path, size_t size)
    {
        if (hasValue_)
        {
            return (path == file_.getPath()) && (size == file_.getSize());
        }
        else
        {
            hasValue_ = file_.create(path, 0700U, size, true);
            return hasValue_;
        }
    }

    /**
     * @brief Report if the segment is initialized with a value.
     */
    bool hasValue()
    {
        return hasValue_;
    }

    /**
     * @brief Get the key of the segment.
     *
     * @note: This is needed because Segment is used as an entry in a Registry.
     */
    utils::String getKey() const
    {
        return file_.getPath();
    }

    /**
     * @brief Set the of the segment
     *
     * @note: This is needed because it is required by the Registry. We dont need to set the key, because the key will
     * be set in Segment.create().
     */
    void setKey(const utils::String&)
    {
    }

    /**
     * @brief Add permission entry to be considered for the segment.
     *
     * Handling of duplicates is considered inside of this function, the
     * caller doesn't have to worry about it.
     * If the given entry leads to additional access permissions to be granted,
     * this function will also trigger the necessary changes for the ACL.
     */
    bool addPermissionEntry(uid_t uid, Permission permission)
    {
        bool created = false;
        bool update  = false;
        // HINT:
        // We can use a reference since adding a new entry will always succeed.
        // The daemon cannot handle registering more than PIPC_MAX_PROCESSES,
        // so if this no. is exceeded the process registration would already have failed.
        auto& entry = *permissions_.get(uid, created);
        if (created || ((entry.permission | permission) != entry.permission))
        {
            entry.permission |= permission;
            update = true;
        }
        if (update)
        {
            return updatePermissions();
        }
        return true;
    }

    /**
     * @brief unlink the File.
     *
     * @return true if successful, false if closing or unlinking failed - errno will store the error.
     */
    bool closeAndUnlink()
    {
        hasValue_ = false;
        permissions_.reset();
        return (file_.close() && file_.unlink());
    }

private:
    /**
     * @brief Access permission entry for a given UID.
     */
    struct PermissionEntry
    {
        /** @brief Method to get the key for the registry. */
        uid_t getKey() const
        {
            return uid;
        }

        /** @brief Method to set the ykey for the registry. */
        void setKey(const uid_t key)
        {
            uid = key;
        }

        uid_t uid;
        Permission permission;
    };

    /**
     * @brief Update the permissions via ACL.
     *
     * @todo
     * Which error handling makes sense here?
     */
    bool updatePermissions()
    {
        bool success = true;
        psx::AccessControlList acl(file_.getFd());
        success = success && acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite);
        success = success && acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone);
        success = success && acl.addPermissionEntry(ACL_OTHER, Permission::kNone);
        for (auto& entry : permissions_)
        {
            success = success && acl.addPermissionEntry(ACL_USER, entry.permission, entry.uid);
        }
        success = success && acl.writePermissionsToFile();
        return success;
    }

    /** @brief The file associated with the Segment. */
    shmem::File file_;
    /** @brief List of access permissions. */
    utils::Registry<uid_t, PermissionEntry, PIPC_MAX_NODES> permissions_;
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
