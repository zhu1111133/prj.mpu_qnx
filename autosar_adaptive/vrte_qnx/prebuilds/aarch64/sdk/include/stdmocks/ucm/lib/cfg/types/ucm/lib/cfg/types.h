//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/types/ucm/lib/cfg/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__TYPES_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__TYPES_H_

#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/model.h"
#include "ucm/lib/cfg/model/policy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

using Result = fun::Result<Model, lib::err::Error>;

constexpr size_t dev_block_size_max{2147483648U};
constexpr size_t dev_erase_size_max{2147483648U};

inline void
load_default_policies(lib::fun::vector<Policy>& policy_list) noexcept
{
    policy_list.emplace_back(("PLATFORM_CORE"), 1, false, true, false, false,
                             true);
    policy_list.emplace_back(("PLATFORM"), -1, true, true, true, true, true);
    policy_list.emplace_back(("APPLICATION_LAYER"), -1, true, true, true, true,
                             true);
}

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__TYPES_H_
