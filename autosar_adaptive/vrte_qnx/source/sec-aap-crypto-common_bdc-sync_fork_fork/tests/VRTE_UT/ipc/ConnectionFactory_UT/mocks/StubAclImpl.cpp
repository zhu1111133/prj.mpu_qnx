/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.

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
    return 0;
}

void* AclImpl::AclGetFd(int shm_fd) const noexcept
{
    return 0;
}

int AclImpl::AclCreateEntry(acl_t aclFd, acl_entry_t* aclEntry) const noexcept
{
    return 0;
}

int AclImpl::AclSetTagType(acl_entry_t aclEntry, acl_tag_t tagType) const noexcept
{
    return 0;
}

int AclImpl::AclSetQualifier(acl_entry_t aclEntry, uid_t* user_id) const noexcept
{
    return 0;
}

int AclImpl::AclGetPermset(acl_entry_t aclEntry, acl_permset_t* aclPermSet) const noexcept
{
    return 0;
}

int AclImpl::AclClearPerms(acl_permset_t aclPermSet) const noexcept
{
    return 0;
}

int AclImpl::AclAddPerm(acl_permset_t aclPermSet, acl_perm_t permType) const noexcept
{
    return 0;
}

int AclImpl::AclCalcMask(acl_t* aclFd) const noexcept
{
    return 0;
}

int AclImpl::AclValid(acl_t aclFd) const noexcept
{
    return 0;
}

int AclImpl::AclSetFd(int shm_fd, acl_t aclFd) const noexcept
{
    return 0;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
