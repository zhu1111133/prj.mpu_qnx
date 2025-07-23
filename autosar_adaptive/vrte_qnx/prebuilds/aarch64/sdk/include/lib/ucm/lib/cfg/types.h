//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///
/// @ingroup bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__TYPES_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__TYPES_H_

#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/model.h"
#include "ucm/lib/cfg/model/policy.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

using Result = fun::Result<Model, lib::err::Error>;

/// @brief Load deafult SWC Category policies.
void load_default_policies(lib::fun::vector<Policy>& policy_list) noexcept;

// the following values are not actually used because the int32 type constraints have the same effect
#if 0
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This variable is a constant so it is defined in the global context.
constexpr size_t dev_block_size_max{2147483647U};
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This variable is a constant so it is defined in the global context.
constexpr size_t dev_erase_size_max{2147483647U};
#endif

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__TYPES_H_
