//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ucm/promise.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_ucmcore

#ifndef UCMS_PLATFORM__UCM_LIB_FUN_UCM__PROMISE_H_
#define UCMS_PLATFORM__UCM_LIB_FUN_UCM__PROMISE_H_

#include <promise>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

template <typename T>
using promise = std::promise<T>;

template <typename T>
promise<T> create_promise()
{
    return promise<T>();
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN_UCM__PROMISE_H_
