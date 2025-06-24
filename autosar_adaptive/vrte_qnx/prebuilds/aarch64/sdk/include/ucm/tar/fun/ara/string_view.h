//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/fun/ara/string_view.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun_types_aracom

#ifndef SAFE_TAR__UCM_TAR_FUN_ARA__STRING_VIEW_H_
#define SAFE_TAR__UCM_TAR_FUN_ARA__STRING_VIEW_H_

#include <ara/core/string_view.h>

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace fun {
// coverity[autosar_cpp14_m3_4_1_violation: FALSE] #49231: Alias declaration identified by its namespace without the risk to be used accidentally
using string_view = ::ara::core::StringView;

}  // namespace fun
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_FUN_ARA__STRING_VIEW_H_
