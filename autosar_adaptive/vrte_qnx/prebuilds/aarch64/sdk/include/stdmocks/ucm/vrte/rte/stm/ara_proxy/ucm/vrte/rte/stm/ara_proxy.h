// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/vrte/rte/stm/ara_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @version
/// @remarks

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_STM__ARA_PROXY_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_STM__ARA_PROXY_H_

#include <chrono>
#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/rte/stm/fg_ident.h"
#include "ucm/lib/rte/stm/fg_state.h"
#include "ucm/vrte/rte/stm/araconv.h"
#include "ucm/vrte/rte/stm/stm_watcher.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

struct AraProxy final : protected bosch::vrte::ucm::mock::Sequence
{
    explicit AraProxy(lib::cfg::Service& ){};

    AraProxy(AraProxy&&)      = delete;
    AraProxy(AraProxy const&) = delete;

    AraProxy& operator=(AraProxy&&)      = delete;
    AraProxy& operator=(AraProxy const&) = delete;

    ~AraProxy() = default;

    bool subscribed() const noexcept { return pop<bool>(); }

    void SubscribeService() noexcept {}
    bool SubscribeServiceOnce() noexcept {return pop<bool>(); }
    void UnsubscribeService() noexcept {}
#ifdef ARA_VERSION_20_11
    void StopUpdateSession() { return pop<lib::err::Error>(); }
#else
    lib::err::Error StopUpdateSession() { return pop<lib::err::Error>(); }
#endif

    lib::err::Error ResetMachine() { return pop<lib::err::Error>(); }
#ifdef ARA_VERSION_20_11
    lib::err::Error StartUpdateSession() { return pop<lib::err::Error>(); }
#else
    lib::err::Error RequestUpdateSession() { return pop<lib::err::Error>(); }
#endif

    lib::err::Error
    PrepareUpdate(const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&)
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error
    VerifyUpdate(const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&)
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error
    PrepareRollback(const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&)
    {
        return pop<lib::err::Error>();
    }
};

}  // namespace stm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_STM__ARA_PROXY_H_
