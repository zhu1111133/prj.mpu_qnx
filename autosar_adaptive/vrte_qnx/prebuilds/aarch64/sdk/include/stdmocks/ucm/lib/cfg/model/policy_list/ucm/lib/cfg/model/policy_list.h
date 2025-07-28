//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/model/policy_list.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__POLICY_LISTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__POLICY_LISTFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/policy.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class PolicyList policy_list.h ucm/lib/cfg/model/policy_list.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

using PolicyIterable = lib::fbs::Iterable<UCMSFlatBuffer::Policy, Policy>;

class PolicyList final : public PolicyIterable
{
public:
    using PolicyIterable::PolicyIterable;

    PolicyList(PolicyList&&)      = default;
    PolicyList(const PolicyList&) = delete;

    PolicyList& operator=(PolicyList&&)      = delete;
    PolicyList& operator=(const PolicyList&) = delete;

    ~PolicyList() override = default;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__POLICY_LIST_FBS_H_
