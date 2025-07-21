//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ipc_processing/lib/fun/ara/string_view.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN_ARA__STRING_VIEW_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN_ARA__STRING_VIEW_H_

// RULECHECKER_comment(1, 4, check_pragma_usage, "AZB-59047 - suppressed warnings to error from external library", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include <ara/core/string_view.h>
#pragma GCC diagnostic pop

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {
namespace lib {
namespace fun {

using string_view = ::ara::core::StringView;

}  // namespace fun
}  // namespace lib
}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN_ARA__STRING_VIEW_H_
