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

/// @file         ucm/lib/err/ara_error.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__ARA_ERROR_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__ARA_ERROR_H_

#include "ucm/lib/err/code.h"
#include "ucm/lib/err/ara_error_codes.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

template <typename T>
inline bool operator==(const T& lhs, const ARACode& rhs)
{
    return static_cast<ARACode>(lhs) == rhs;
}

template <typename T>
inline bool operator==(const ARACode& lhs, const T& rhs)
{
    return lhs == static_cast<ARACode>(rhs);
}

template <typename T>
inline bool operator!=(const T& lhs, const ARACode& rhs)
{
    return !(lhs == rhs);
}

template <typename T>
inline bool operator!=(const ARACode& lhs, const T& rhs)
{
    return !(lhs == rhs);
}

#if defined(__GNUC__)
// RULECHECKER_comment(1, 2, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#endif

class DomainARA : public Domain
{
public:
    constexpr explicit DomainARA() noexcept : Domain(1) {}

    DomainARA(DomainARA&&)                 = delete;
    DomainARA(const DomainARA&)            = delete;

    DomainARA& operator=(DomainARA&&)      = delete;
    DomainARA& operator=(const DomainARA&) = delete;

    ~DomainARA()                           = default;

    char const* name() const noexcept override;

    char const* message(value_type value) const noexcept override;
};

#if defined(__GNUC__)
// RULECHECKER_comment(1, 1, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic pop
#endif

namespace internal {
constexpr DomainARA domain_ara_object{};
}  // namespace internal

constexpr const Domain& domain_ara_object_get() noexcept
{
    return internal::domain_ara_object;
}

constexpr Code make_error_code(ARACode ev) noexcept
{
    return Code(static_cast<value_type>(ev), domain_ara_object_get());
}

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__ARA_ERROR_H_
