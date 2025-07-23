//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file      Acl.hpp
/// @brief     Class definition for the ACL system calls interface. It will provide the wrapper for
/// acl system calls functions to avoid using system calls directly.
/// @author    VRTE Security Team
/// @copyright 2023

#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_ACL_HPP
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_ACL_HPP
#include <memory>

#include <sys/acl.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <sys/types.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

///
//- @interface Acl
/// @brief A common interface for Acl system calls. It will provide the wrapper for acl system calls
/// functions to avoid using system calls directly.
///
class Acl
{
public:
    /// @brief Constructor.
    Acl() = default;

    /// @brief Destructor.
    virtual ~Acl() = default;

    /// @brief release memory allocated to an ACL data object
    /// @param[in] obj_p: ACL data object
    /// @returns the value 0 if successful; otherwise the value -1 is returned and the global
    /// variable errno is set to indicate the error.
    virtual int AclFree(void* obj_p) const noexcept = 0;

    /// @brief Get an ACL by file descriptor
    /// @param[in] shm_fd: Shm file descriptor
    /// @returns On success, returns a pointer to the working storage. On error, a value of
    /// (acl_t)NULL shall be returned
    virtual void* AclGetFd(int shm_fd) const noexcept = 0;

    /// @brief Create an entry in an access control list
    /// @param[in] aclFd: The address of a pointer to the ACL
    /// @param[out] aclEntry: A pointer to a location where the function can store a pointer to the
    /// new entry
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclCreateEntry(acl_t aclFd, acl_entry_t* aclEntry) const noexcept = 0;

    /// @brief Set the tag type of an ACL entry
    /// @param[in] aclEntry: The descriptor of the ACL entry
    /// @param[in] tagType: ACL tag type
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclSetTagType(acl_entry_t aclEntry, acl_tag_t tagType) const noexcept = 0;

    /// @brief Set the qualifier for an ACL entry
    /// @param[in] aclEntry: The descriptor of the ACL entry
    /// @param[in] user_id: A pointer to the user id
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclSetQualifier(acl_entry_t aclEntry, uid_t* user_id) const noexcept = 0;

    /// @brief Get a permission set from an ACL entry
    /// @param[in] aclEntry: The descriptor of the ACL entry
    /// @param[out] aclPermSet: A pointer to a location where the function can store the permission
    /// set
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclGetPermset(acl_entry_t aclEntry, acl_permset_t* aclPermSet) const noexcept = 0;

    /// @brief Clear all permissions from an ACL permission set
    /// @param[in] aclPermSet: A pointer to a location where the function can store the permission
    /// set
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclClearPerms(acl_permset_t aclPermSet) const noexcept = 0;

    /// @brief Add a permission to an ACL permission set
    /// @param[in] aclPermSet: A pointer to a location where the function can store the permission
    /// set
    /// @param[in] permType: ACL permission type
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclAddPerm(acl_permset_t aclPermSet, acl_perm_t permType) const noexcept = 0;

    /// @brief Calculate the group class mask for an ACL
    /// @param[in] aclFd: The address of a pointer to the ACL
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclCalcMask(acl_t* aclFd) const noexcept = 0;

    /// @brief Validate an ACL
    /// @param[in] aclFd: The address of a pointer to the ACL
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclValid(acl_t aclFd) const noexcept = 0;

    /// @brief Calculate the group class mask for an ACL
    /// @param[in] shm_fd: Shm file descriptor
    /// @param[in] aclFd: The address of a pointer to the ACL
    /// @returns Returns 0 on success, -1 otherwise
    virtual int AclSetFd(int shm_fd, acl_t aclFd) const noexcept = 0;

protected:
    Acl(const Acl&) = default;
    Acl& operator=(const Acl&) = default;
    Acl(Acl&&) = default;
    Acl& operator=(Acl&&) = default;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
