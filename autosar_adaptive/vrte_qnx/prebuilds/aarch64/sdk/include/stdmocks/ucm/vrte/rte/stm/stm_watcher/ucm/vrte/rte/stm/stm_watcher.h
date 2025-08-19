//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/vrte/rte/stm/stm_watcher/ucm/vrte/rte/stm/stm_watcher.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_stm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__STM_WATCHER_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__STM_WATCHER_H_

#include <cstdint>
#include <mutex>

#include "ucm/lib/ara/ara_types.h"
#include "ucm/vrte/rte/stm/aracom_includes.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

class STMWatcher final : virtual protected ucm::mock::Sequence
{
public:
    using proxy_t    = ::ara::sm::update_request::proxy::UpdateRequestProxy;
    using instance_t = ::ara::core::InstanceSpecifier;
    enum class STMStatus : uint8_t
    {
        kNotPresent,
        kPresent
    };

    explicit STMWatcher(instance_t&) noexcept {};

    STMWatcher(STMWatcher&&)      = delete;
    STMWatcher(STMWatcher const&) = delete;

    STMWatcher& operator=(STMWatcher&&)      = delete;
    STMWatcher& operator=(STMWatcher const&) = delete;

    ~STMWatcher() noexcept {};

    void subscribe() noexcept {};
    bool subscribe_once() noexcept { return pop<bool>(); };
    void unsubscribe() noexcept {};
    STMStatus status() const noexcept { return pop<STMStatus>(); };
    proxy_t* proxy() const noexcept { return pop<proxy_t*>(); };
};

}  // namespace stm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__STM_WATCHER_H_
