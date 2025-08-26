//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/service/ucm/lib/rte/sys/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__SERVICE_H_

#include <set>
#include <memory>

#include "ucm/mock/sequence.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/rte/sys/thread_pool_entry.h"
#include "ucm/lib/rte/sys/thread_factory_entry.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class Service final : public app::Service, virtual protected ucm::mock::Sequence
{
public:
    using TPEntry = ThreadPoolEntry;
    using TFEntry = ThreadFactoryEntry;

    struct PoolsConfig
    {
        TFEntry::Config sys{};
        TFEntry::Config fio{};
        TFEntry::Config dev{};
        TFEntry::Config com{};
        TFEntry::Config cpu{};
    };

    explicit Service(cfg::Service&) : app::Service("name") {}

    Service(Service&&)                 = delete;
    Service(const Service&)            = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service()                         = default;

    ThreadPool& get(TPEntry::Type) noexcept { return pop<ThreadPool&>(); }

    bool install(TFEntry::Type, TFEntry::Item&&) noexcept
    {
        return pop<bool>();
    }

    const PoolsConfig& pools_config() const noexcept { return pop<PoolsConfig&>(); }

protected:
    bool setup_nolock() noexcept override { return pop<bool>(); }

    bool startoff_nolock() noexcept override { return pop<bool>(); }

    bool shutdown_nolock() noexcept override { return pop<bool>(); }
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__SERVICE_H_
