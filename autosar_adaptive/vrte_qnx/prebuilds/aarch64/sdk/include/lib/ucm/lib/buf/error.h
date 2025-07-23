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

/// @file         ucm/lib/buf/error.h
/// @brief        Flexible buffers error handling.
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_buf

#ifndef UCM_AAP_LIBRARY__UCM_LIB_BUF__ERROR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_BUF__ERROR_H_

#include <system_error>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/error_code.h"

/// @addtogroup bosch_vrte_ucm_lib_buf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace buf {

/// @brief Error values associated with this Error domain.
enum class ErrorValue : ucm::err::value_type
{
    kSuccess,      ///< Result of operation is OK
    kFailure,      ///< Result of operation is KO
    kOverrun,      ///< The loaded data will exceed buffer capacity
    kUnderrun,     ///< The loaded data is less than requested
    kNoFreeSlots,  ///< No free slots to register resource
    kInvalidBuff,  ///< Invalid internal buffer
};

#if defined(__GNUC__)
// RULECHECKER_comment(1, 2, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#endif

class UCM_LIB_BUF_ErrorDomain : public ErrorDomain
{
    constexpr static ucm::err::id_type kId{0x8830300000000022};

public:
    constexpr explicit UCM_LIB_BUF_ErrorDomain() noexcept : ErrorDomain(kId) {}

    char const* name() const noexcept override;

    char const* message(ucm::err::value_type value) const noexcept override;
};

#if defined(__GNUC__)
// RULECHECKER_comment(1, 1, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic pop
#endif

namespace internal {
constexpr UCM_LIB_BUF_ErrorDomain ucm_buf_error_domain{};
}  // namespace internal

constexpr const ErrorDomain& UCM_LIB_BUF_ErrorDomain_Get() noexcept
{
    return internal::ucm_buf_error_domain;
}

constexpr ErrorCode make_error_code(ErrorValue ev) noexcept
{
    return ErrorCode(static_cast<ucm::err::value_type>(ev),
                     UCM_LIB_BUF_ErrorDomain_Get());
}

}  // namespace buf
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_BUF__ERROR_H_
