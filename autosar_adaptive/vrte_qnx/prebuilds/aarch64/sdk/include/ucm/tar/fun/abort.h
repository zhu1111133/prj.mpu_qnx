//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/fun/abort.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun

#ifndef SAFE_TAR__UCM_TAR_FUN__ABORT_H_
#define SAFE_TAR__UCM_TAR_FUN__ABORT_H_

#include "ucm/ucms-safe-tar-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include <ara/core/abort.h>
#else
#include <cstdlib>
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace fun {

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
// RULECHECKER_comment(1, 2, check_pragma_usage, "External tooling requires pragma", false)
#pragma CTC ANNOTATION "the function calls std::abort() for program termination"
#pragma CTC SKIP
#endif


#if defined(UCMS_CPPTYPES_ARACORE)
[[noreturn]] inline void abort(const char* message = "") noexcept
{
    ::ara::core::Abort(message);
}
#else
[[noreturn]] inline void abort(const char* message = "") noexcept
{
    (void)message;
    std::abort();
}
#endif


#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
// RULECHECKER_comment(1, 1, check_pragma_usage, "External tooling requires pragma", false)
#pragma CTC ENDSKIP
#endif

}  // namespace fun
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_FUN__ABORT_H_
