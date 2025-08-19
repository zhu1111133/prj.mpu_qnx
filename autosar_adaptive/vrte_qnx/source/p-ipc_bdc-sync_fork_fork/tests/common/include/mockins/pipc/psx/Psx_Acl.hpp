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

#ifndef PIPC_PSX_PSX_ACL_HPP
#define PIPC_PSX_PSX_ACL_HPP

// For avoiding a redefinition of the posix-interface it is necessary to make it uniq.
// Here used the renaming of namespace from pipc->orgpipc.
#ifndef POSIX_ACL_UT
#    undef PIPC_PSX_PSX_ACL_HPP
#    define pipc orgpipc
#    include "pipc/psx/Psx_Acl.hpp"
#    undef pipc
#endif
#include "mocks/pipc/psx/Mock_Psx_Acl.hpp"

namespace pipc
{
namespace psx
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
extern Mock_Acl* MockAcl;
#ifndef POSIX_ACL_UT
static bool posixAclMockActive = true;
#endif
} // namespace mock

inline namespace mockin
{

static inline acl_t acl_init(int count)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_init(count);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_init(count) : ::orgpipc::psx::acl_init(count);
#endif
}

static inline int acl_free(void* obj_p)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_free(obj_p);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_free(obj_p) : ::orgpipc::psx::acl_free(obj_p);
#endif
}

static inline int acl_valid(acl_t acl)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_valid(acl);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_valid(acl) : ::orgpipc::psx::acl_valid(acl);
#endif
}

static inline int acl_set_fd(int fd, acl_t acl)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_set_fd(fd, acl);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_set_fd(fd, acl) : ::orgpipc::psx::acl_set_fd(fd, acl);
#endif
}

static inline int acl_set_file(const char* path_p, acl_type_t type, acl_t acl)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_set_file(path_p, type, acl);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_set_file(path_p, type, acl)
                                    : ::orgpipc::psx::acl_set_file(path_p, type, acl);
#endif
}

static inline int acl_create_entry(acl_t* acl_p, acl_entry_t* entry_p)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_create_entry(acl_p, entry_p);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_create_entry(acl_p, entry_p)
                                    : ::orgpipc::psx::acl_create_entry(acl_p, entry_p);
#endif
}

static inline int acl_set_tag_type(acl_entry_t entry_d, acl_tag_t tag_type)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_set_tag_type(entry_d, tag_type);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_set_tag_type(entry_d, tag_type)
                                    : ::orgpipc::psx::acl_set_tag_type(entry_d, tag_type);
#endif
}

static inline int acl_set_qualifier(acl_entry_t entry_d, const void* tag_qualifier_p)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_set_qualifier(entry_d, tag_qualifier_p);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_set_qualifier(entry_d, tag_qualifier_p)
                                    : ::orgpipc::psx::acl_set_qualifier(entry_d, tag_qualifier_p);
#endif
}

static inline int acl_get_permset(acl_entry_t entry_d, acl_permset_t* permset_p)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_get_permset(entry_d, permset_p);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_get_permset(entry_d, permset_p)
                                    : ::orgpipc::psx::acl_get_permset(entry_d, permset_p);
#endif
}

static inline int acl_add_perm(acl_permset_t permset_d, acl_perm_t perm)
{
#ifdef POSIX_ACL_UT
    return mock::MockAcl->acl_add_perm(permset_d, perm);
#else
    return mock::posixAclMockActive ? mock::MockAcl->acl_add_perm(permset_d, perm)
                                    : ::orgpipc::psx::acl_add_perm(permset_d, perm);
#endif
}

} // namespace mockin
} // namespace psx
} // namespace pipc

#endif
