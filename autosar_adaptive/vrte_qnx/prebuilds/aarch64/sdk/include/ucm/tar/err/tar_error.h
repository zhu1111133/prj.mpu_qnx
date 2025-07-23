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

/// @file         ucm/tar/err/tar_error.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR_ERR__TAR_ERROR_H_
#define SAFE_TAR__UCM_TAR_ERR__TAR_ERROR_H_

#include "ucm/tar/err/code.h"
#include "ucm/tar/err/tar_error_codes.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace err {

template <typename T>
inline bool operator==(const T& lhs, const TARCode& rhs)
{
    return static_cast<TARCode>(lhs) == rhs;
}

template <typename T>
inline bool operator==(const TARCode& lhs, const T& rhs)
{
    return lhs == static_cast<TARCode>(rhs);
}

template <typename T>
inline bool operator!=(const T& lhs, const TARCode& rhs)
{
    return !(lhs == rhs);
}

template <typename T>
inline bool operator!=(const TARCode& lhs, const T& rhs)
{
    return !(lhs == rhs);
}

#if defined(__GNUC__)
// RULECHECKER_comment(1, 2, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#endif

class DomainTAR : public Domain
{
public:
    constexpr explicit DomainTAR() noexcept : Domain(1) {}

    DomainTAR(DomainTAR&&)      = delete;
    DomainTAR(const DomainTAR&) = delete;

    DomainTAR& operator=(DomainTAR&&)      = delete;
    DomainTAR& operator=(const DomainTAR&) = delete;

    ~DomainTAR() = default;

    char const* name() const noexcept override;

    char const* message(value_type value) const noexcept override;
};

#if defined(__GNUC__)
// RULECHECKER_comment(1, 1, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic pop
#endif

namespace internal {
constexpr DomainTAR domain_tar_object{};
}  // namespace internal

constexpr const Domain& domain_tar_object_get() noexcept
{
    return internal::domain_tar_object;
}

constexpr Code make_error_code(TARCode ev) noexcept
{
    return Code(static_cast<value_type>(ev), domain_tar_object_get());
}

}  // namespace err
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_ERR__TAR_ERROR_H_
