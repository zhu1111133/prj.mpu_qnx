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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/fun/abort/ucm/lib/fun/abort.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__ABORT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__ABORT_H_

#include "ucm/mock/sequence.h"
#include <functional>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

using AbortHandle = std::function<void() noexcept>;

inline void set_handle(AbortHandle&&) noexcept {}
inline void call_abort_handle() noexcept {}

inline void abort(const char* message = "") noexcept
{
    (void)message;
    // Execute the function retrieved with the pop()
    ucm::mock::Sequence::pop<std::function<void()>>()();
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN__ABORT_H_
