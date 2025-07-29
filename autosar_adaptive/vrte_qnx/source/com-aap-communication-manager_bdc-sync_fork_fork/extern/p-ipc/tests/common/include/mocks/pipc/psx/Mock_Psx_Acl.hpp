//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PSX_MOCK_MOCK_PSX_ACL_HPP
#define PIPC_PSX_MOCK_MOCK_PSX_ACL_HPP

#include <gmock/gmock.h>
#include <sys/acl.h>

namespace pipc
{
namespace psx
{
namespace mock
{

class Mock_Acl
{
public:
    MOCK_METHOD(acl_t, acl_init, (int count));
    MOCK_METHOD(int, acl_free, (void* obj_p));
    MOCK_METHOD(int, acl_valid, (acl_t acl));
    MOCK_METHOD(int, acl_set_fd, (int fd, acl_t acl));
    MOCK_METHOD(int, acl_set_file, (const char* path_p, acl_type_t type, acl_t acl));
    MOCK_METHOD(int, acl_create_entry, (acl_t * acl_p, acl_entry_t* entry_p));
    MOCK_METHOD(int, acl_set_tag_type, (acl_entry_t entry_d, acl_tag_t tag_type));
    MOCK_METHOD(int, acl_set_qualifier, (acl_entry_t entry_d, const void* tag_qualifier_p));
    MOCK_METHOD(int, acl_get_permset, (acl_entry_t entry_d, acl_permset_t* permset_p));
    MOCK_METHOD(int, acl_add_perm, (acl_permset_t permset_d, acl_perm_t perm));
};
} // namespace mock
} // namespace psx
} // namespace pipc

#endif
