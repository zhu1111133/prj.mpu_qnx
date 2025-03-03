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
/// @file      AclImpl.hpp
/// @brief     Class definition for the ACL system calls wrapper
/// @author    VRTE Security Team
/// @copyright 2023

#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_ACLIMPL_HPP
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_ACLIMPL_HPP

#include <Acl.hpp>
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
/// @class AclImpl
/// @brief Class definition for the ACL system calls wrapper.
///
class AclImpl final : public Acl
{
public:
    int AclFree(void* obj_p) const noexcept override;

    ///@brief Definition for Acl::AclGetFd wrapper function
    ///@param[in] shm_fd: Shm file descriptor
    ///@returns On success, returns a pointer to the working storage. On error, a value of
    ///(acl_t)NULL shall be returned.
    void* AclGetFd(int shm_fd) const noexcept override;

    ///@brief Definition for Acl::AclCreateEntry wrapper function
    ///@param[in] aclFd: The address of a pointer to the ACL
    ///@param[out] aclEntry: A pointer to a location where the function can store a pointer to the
    ///new entry
    ///@returns Returns 0 on success, -1 otherwise
    int AclCreateEntry(acl_t aclFd, acl_entry_t* aclEntry) const noexcept override;

    ///@brief Definition for Acl::AclSetTagType wrapper function
    ///@param[in] aclEntry: The descriptor of the ACL entry
    ///@param[in] tagType: ACL tag type
    ///@returns Returns 0 on success, -1 otherwise
    int AclSetTagType(acl_entry_t aclEntry, acl_tag_t tagType) const noexcept override;

    ///@brief Definition for Acl::AclSetQualifier wrapper function
    ///@param[in] aclEntry: The descriptor of the ACL entry
    ///@param[in] user_id: A pointer to the user id
    ///@returns Returns 0 on success, -1 otherwise
    int AclSetQualifier(acl_entry_t aclEntry, uid_t* user_id) const noexcept override;

    ///@brief Definition for Acl::AclGetPermset wrapper function
    ///@param[in] aclEntry: The descriptor of the ACL entry
    ///@param[out] aclPermSet: A pointer to a location where the function can store the permission
    ///set
    ///@returns Returns 0 on success, -1 otherwise
    int AclGetPermset(acl_entry_t aclEntry, acl_permset_t* aclPermSet) const noexcept override;

    ///@brief Definition for Acl::AclClearPerms wrapper function
    ///@param[in] aclPermSet: A pointer to a location where the function can store the permission
    ///set
    ///@returns Returns 0 on success, -1 otherwise
    int AclClearPerms(acl_permset_t aclPermSet) const noexcept override;

    ///@brief Definition for Acl::AclAddPerm wrapper function
    ///@param[in] aclPermSet: A pointer to a location where the function can store the permission
    ///set
    ///@param[in] permType: ACL permission type
    ///@returns Returns 0 on success, -1 otherwise
    int AclAddPerm(acl_permset_t aclPermSet, acl_perm_t permType) const noexcept override;

    ///@brief Definition for Acl::AclCalcMask wrapper function
    ///@param[in] aclFd: The address of a pointer to the ACL
    ///@returns Returns 0 on success, -1 otherwise
    int AclCalcMask(acl_t* aclFd) const noexcept override;

    ///@brief Definition for Acl::AclValid wrapper function
    ///@param[in] aclFd: The address of a pointer to the ACL
    ///@returns Returns 0 on success, -1 otherwise
    int AclValid(acl_t aclFd) const noexcept override;

    ///@brief Definition for Acl::AclSetFd wrapper function
    ///@param[in] shm_fd: Shm file descriptor
    ///@param[in] aclFd: The address of a pointer to the ACL
    ///@returns Returns 0 on success, -1 otherwise
    int AclSetFd(int shm_fd, acl_t aclFd) const noexcept override;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
