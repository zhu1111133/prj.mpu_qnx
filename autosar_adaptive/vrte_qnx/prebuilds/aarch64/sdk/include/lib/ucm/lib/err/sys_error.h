//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/err/sys_error.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__SYS_ERROR_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__SYS_ERROR_H_

#include "ucm/lib/err/code.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

#if defined(__GNUC__)
// RULECHECKER_comment(1, 2, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#endif

class DomainSYS : public Domain
{
public:
    constexpr explicit DomainSYS() noexcept : Domain(0) {}

    DomainSYS(DomainSYS&&)                 = delete;
    DomainSYS(const DomainSYS&)            = delete;

    DomainSYS& operator=(DomainSYS&&)      = delete;
    DomainSYS& operator=(const DomainSYS&) = delete;

    ~DomainSYS()                           = default;

    char const* name() const noexcept override;

    char const* message(value_type value) const noexcept override;
};

#if defined(__GNUC__)
// RULECHECKER_comment(1, 1, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic pop
#endif

namespace internal {
constexpr DomainSYS domain_system_object{};
}  // namespace internal

constexpr const Domain& domain_sys_object_get() noexcept
{
    return internal::domain_system_object;
}

constexpr Code make_error_code(int ev) noexcept
{
    return Code(static_cast<value_type>(ev), domain_sys_object_get());
}

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__SYS_ERROR_H_
