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
/// @file      AclImpl.cpp
/// @brief     Class implementation for the ACL system calls wrapper
/// @author    VRTE Security Team
/// @copyright 2023

#include "AclImpl.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

int AclImpl::AclFree(void* obj_p) const noexcept
{
    return acl_free(obj_p);
}

void* AclImpl::AclGetFd(int shm_fd) const noexcept
{
    return acl_get_fd(shm_fd);
}

int AclImpl::AclCreateEntry(acl_t aclFd, acl_entry_t* aclEntry) const noexcept
{
    return acl_create_entry(&aclFd, aclEntry);
}

int AclImpl::AclSetTagType(acl_entry_t aclEntry, acl_tag_t tagType) const noexcept
{
    return acl_set_tag_type(aclEntry, tagType);
}

int AclImpl::AclSetQualifier(acl_entry_t aclEntry, uid_t* user_id) const noexcept
{
    return acl_set_qualifier(aclEntry, user_id);
}

int AclImpl::AclGetPermset(acl_entry_t aclEntry, acl_permset_t* aclPermSet) const noexcept
{
    return acl_get_permset(aclEntry, aclPermSet);
}

int AclImpl::AclClearPerms(acl_permset_t aclPermSet) const noexcept
{
    return acl_clear_perms(aclPermSet);
}

int AclImpl::AclAddPerm(acl_permset_t aclPermSet, acl_perm_t permType) const noexcept
{
    return acl_add_perm(aclPermSet, permType);
}

int AclImpl::AclCalcMask(acl_t* aclFd) const noexcept
{
    return acl_calc_mask(aclFd);
}

int AclImpl::AclValid(acl_t aclFd) const noexcept
{
    return acl_valid(aclFd);
}

int AclImpl::AclSetFd(int shm_fd, acl_t aclFd) const noexcept
{
    return acl_set_fd(shm_fd, aclFd);
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
