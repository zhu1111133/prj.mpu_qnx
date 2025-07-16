/// @copyright 2023 ETAS. All rights reserved.

#ifndef TESTS_UT_IPC_UDSSHM_MOCKS_MOCKACL_HPP
#define TESTS_UT_IPC_UDSSHM_MOCKS_MOCKACL_HPP

#include "Acl.hpp"


#include <gmock/gmock.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace ut
{
using namespace ::testing;

class MockAcl : public Acl
{
public:
    MOCK_METHOD(int, AclFree, (void*), (const, noexcept, override));
    MOCK_METHOD(void*, AclGetFd, (int fd), (const, noexcept, override));
    MOCK_METHOD(int, AclCreateEntry, (acl_t aclFd, acl_entry_t* aclEntry), (const, noexcept, override));
    MOCK_METHOD(int, AclSetTagType, (acl_entry_t aclEntry, acl_tag_t tagType), (const, noexcept, override));
    MOCK_METHOD(int, AclSetQualifier, (acl_entry_t aclEntry, uid_t* user_id), (const, noexcept, override));
    MOCK_METHOD(int, AclGetPermset, (acl_entry_t aclEntry, acl_permset_t *aclPermSet), (const, noexcept, override));
    MOCK_METHOD(int, AclClearPerms, (acl_permset_t aclPermSet), (const, noexcept, override));
    MOCK_METHOD(int, AclAddPerm, (acl_permset_t aclPermSet, acl_perm_t permType), (const, noexcept, override));
    MOCK_METHOD(int, AclCalcMask, (acl_t* aclFd), (const, noexcept, override));
    MOCK_METHOD(int, AclValid, (acl_t aclFd), (const, noexcept, override));
    MOCK_METHOD(int, AclSetFd, (int shm_fd, acl_t aclFd), (const, noexcept, override));

};

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
