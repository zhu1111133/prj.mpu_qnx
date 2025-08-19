//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file         ucm/vrte/rte/stm/araconv.h
/// \brief
/// \copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// \author
/// \version
/// \remarks
/// \ingroup      bosch_vrte_ucm_vrte_rte_stm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARACONV_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARACONV_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/vrte/rte/stm/aracom_includes.h"

/// @addtogroup bosch_vrte_ucm_vrte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

using StmValueTypeRaw = ::ara::sm::stmStateManagementErrorType;

/// @brief Represents the state of STM.
enum class StmValueType : std::uint8_t
{
    kSuccess =
        0U,  ///< FunctionGroup State change request was executed successfully
    kInvalid =
        1U,  ///< FunctionGroup State change request was invalid e,g, unknown state
    kFailed =
        2U,  ///< FunctionGroup State change request failed due to other reason
    kDelay =
        3U,  ///< FunctionGroup State change request failed due to other reason
    kRejected =
        5U,  ///< Requested operation was rejected due to State Managements/machines internal state
    kVerifyFailed   = 6U,  ///< Verification step of update failed.
    kPrepareFailed  = 7U,  ///< Preparation step of update failed.
    kRollbackFailed = 8U,  ///< Rollback step of update failed
#ifndef ARA_VERSION_20_11
    kNotAllowedMultipleUpdateSessions =
        9U  ///< Request Update session rejected in case of an already active update session
#endif
};

/// @brief Error codes returned by STM API
enum class StmErrorType : std::uint8_t
{
    kSuccess,       ///< State change OK
    kFailure,       ///< State change failed
    kPending,       ///< State change pending
    kTimeout,       ///< State change timeout
    kService,       ///< State change cannot happen as STM is unavailable
    kMissing,       ///< A required component was not found
    kWorking,       ///< An operation is already underway
    kMismatch,      ///< Mismatch between the request and response
    kInternal,      ///< Internal error
    kExternal,      ///< External error
    kInvalidState,  ///< Invalid FG State
    kDuplicate,     ///< A unique component is already created/registered
};

/// \brief AraConv provides methods to coovert internal types to ara defined
/// types and vice-versa.
class Araconv
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_stm__Araconv, CTor);
    FRIEND_TEST(Test__ucm_vrte_stm__Araconv, StatusCstr);
    FRIEND_TEST(Test__ucm_vrte_stm__Araconv, ValueTranslate);
    FRIEND_TEST(Test__ucm_vrte_stm__Araconv, ErrorTranslate);
#endif

public:
    /// \brief Default constructor
    Araconv() = default;

    Araconv(Araconv&&)      = delete;
    Araconv(Araconv const&) = delete;

    Araconv& operator=(Araconv&&)      = delete;
    Araconv& operator=(Araconv const&) = delete;

    virtual ~Araconv() = default;

    /// @brief Convert status from enum to string.
    /// @param [IN] status of type enum class PackageManagementStatusType : std::uint8_t
    /// @return Status in the form of string
    static lib::fun::string status_cstr(StmValueTypeRaw status) noexcept;

    static lib::err::Error translate(StmValueTypeRaw status) noexcept;
    static lib::err::Error translate(StmValueType status) noexcept;
    static lib::err::Error translate(StmErrorType status) noexcept;
};

}  // namespace stm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARACONV_H_
