//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file         ucm/vrte/rte/stm/araconv.h
/// \brief
/// \copyright    Robert Bosch GmbH 2023
/// \author
/// \version
/// \remarks
/// \ingroup      bosch_vrte_ucm_vrte_rte_stm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARACONV_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARACONV_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/fun/vector.h"

#include "ucm/lib/types.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/vrte/rte/stm/aracom_includes.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

using StmValueTypeRaw = ::ara::sm::stmStateManagementErrorType;

enum class StmValueType : std::uint8_t
{
    kSuccess        = 0U,
    kInvalid        = 1U,
    kFailed         = 2U,
    kDelay          = 3U,
    kRejected       = 5U,
    kVerifyFailed   = 6U,
    kPrepareFailed  = 7U,
    kRollbackFailed = 8U,
#ifndef ARA_VERSION_20_11
    kNotAllowedMultipleUpdateSessions = 9U
#endif
};

enum class StmErrorType : std::uint8_t
{
    kSuccess,
    kFailure,
    kPending,
    kTimeout,
    kService,
    kMissing,
    kWorking,
    kMismatch,
    kInternal,
    kExternal,
    kInvalidState,
    kDuplicate,
};

class Araconv : protected bosch::vrte::ucm::mock::Sequence
{

public:
    Araconv() = default;

    Araconv(Araconv&&)      = delete;
    Araconv(Araconv const&) = delete;

    Araconv& operator=(Araconv&&)      = delete;
    Araconv& operator=(Araconv const&) = delete;

    virtual ~Araconv() = default;

    static lib::fun::string status_cstr(StmValueTypeRaw) noexcept
    {
        return pop<const char*>();
    }

    static lib::err::Error translate(StmValueTypeRaw) noexcept
    {
        return pop<lib::err::Error>();
    }

    static lib::err::Error translate(StmValueType) noexcept
    {
        return pop<lib::err::Error>();
    }

    static lib::err::Error translate(StmErrorType) noexcept
    {
        return pop<lib::err::Error>();
    }
};

}  // namespace stm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARACONV_H_
