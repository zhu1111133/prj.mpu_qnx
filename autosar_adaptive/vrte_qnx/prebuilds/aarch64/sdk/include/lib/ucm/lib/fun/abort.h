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

/// @file         ucm/lib/fun/abort.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__ABORT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__ABORT_H_

#include <functional>

#include "ucm/ucm-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include <ara/core/abort.h>
#else
#include <cstdlib>
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

using AbortHandle = std::function<void()>;

void set_handle(AbortHandle&& handle) noexcept;
void call_abort_handle() noexcept;


#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#   pragma CTC ANNOTATION This function cannot be covered in tests, the function calls std::abort() for program termination.
#   pragma CTC SKIP
#endif

#if defined(UCMS_CPPTYPES_ARACORE)
// CTC_no_coverage_comment: the function calls std::abort() for program termination
[[noreturn]] inline void abort(const char* message = "") noexcept
{
    call_abort_handle();
    ::ara::core::Abort(message);
}
#else
[[noreturn]] inline void abort(const char* message = "") noexcept
{
    (void)message;
    call_abort_handle();
    std::abort();
}
#endif

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#   pragma CTC ENDSKIP
#endif

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN__ABORT_H_
