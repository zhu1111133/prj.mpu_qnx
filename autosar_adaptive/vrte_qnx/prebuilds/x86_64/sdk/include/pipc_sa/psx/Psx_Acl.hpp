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

#ifndef PIPC_SA_PSX_PSX_ACL_HPP
#define PIPC_SA_PSX_PSX_ACL_HPP

#include <sys/acl.h>

namespace pipc_sa
{
namespace psx
{
/** @brief Redirection to acl_init. */
static inline acl_t acl_init(int count)
{
    return ::acl_init(count);
}

/** @brief Redirection to acl_free. */
static inline int acl_free(void* obj_p)
{
    return ::acl_free(obj_p);
}

/** @brief Redirection to acl_valid. */
static inline int acl_valid(acl_t acl)
{
    return ::acl_valid(acl);
}

/** @brief Redirection to acl_set_fd. */
static inline int acl_set_fd(int fd, acl_t acl)
{
    return ::acl_set_fd(fd, acl);
}

/** @brief Redirection to acl_set_file. */
static inline int acl_set_file(const char* path_p, acl_type_t type, acl_t acl)
{
    return ::acl_set_file(path_p, type, acl);
}

/** @brief Redirection to acl_create_entry. */
static inline int acl_create_entry(acl_t* acl_p, acl_entry_t* entry_p)
{
    return ::acl_create_entry(acl_p, entry_p);
}

/** @brief Redirection to acl_set_tag_type. */
static inline int acl_set_tag_type(acl_entry_t entry_d, acl_tag_t tag_type)
{
    return ::acl_set_tag_type(entry_d, tag_type);
}

/** @brief Redirection to acl_set_qualifier. */
static inline int acl_set_qualifier(acl_entry_t entry_d, const void* tag_qualifier_p)
{
    return ::acl_set_qualifier(entry_d, tag_qualifier_p);
}

/** @brief Redirection to acl_get_permset. */
static inline int acl_get_permset(acl_entry_t entry_d, acl_permset_t* permset_p)
{
    return ::acl_get_permset(entry_d, permset_p);
}

/** @brief Redirection to acl_add_perm. */
static inline int acl_add_perm(acl_permset_t permset_d, acl_perm_t perm)
{
    return ::acl_add_perm(permset_d, perm);
}
} // namespace psx
} // namespace pipc_sa

#endif
