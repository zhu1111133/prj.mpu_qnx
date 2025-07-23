//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/stm/fg_store/ucm/lib/rte/stm/fg_store.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_STORE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_STORE_H_

#include <memory>
#include <unordered_map>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/set.h"
#include "ucm/lib/rte/stm/error.h"
#include "ucm/lib/rte/stm/fg_entry.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

class FG_Store final : virtual protected ucm::mock::Sequence
{
public:
    explicit FG_Store(fun::set<FG_State>&&) {}

    FG_Store(FG_Store&&)                 = delete;
    FG_Store(FG_Store const&)            = delete;

    FG_Store& operator=(FG_Store&&)      = delete;
    FG_Store& operator=(FG_Store const&) = delete;

    ~FG_Store()                          = default;

    bool is_state_allowed(const FG_State&) noexcept { return pop<bool>(); }

    OldError insert(FG_Ident&&, FG_State&&) noexcept { return pop<OldError>(); }

    OldError remove(const FG_Ident&) noexcept { return pop<OldError>(); }

    FG_Entry* lookup(const FG_Ident&) noexcept { return pop<FG_Entry*>(); }

    OldError req_change(const FG_Ident&, FG_State&&) noexcept
    {
        return pop<OldError>();
    }

    OldError ack_change(const FG_Ident&) noexcept { return pop<OldError>(); }

    OldError clr_change(const FG_Ident&) noexcept { return pop<OldError>(); }

    OldError clr_change(const FG_Ident&, FG_State&&) noexcept
    {
        return pop<OldError>();
    }
};

}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_STORE_H_
