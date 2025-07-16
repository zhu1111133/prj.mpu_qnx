//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/ppl/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__SERVICE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__SERVICE_H_

#include <array>
#include "ucm/lib/fun/vector.h"
#include <memory>

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/ppl/pipeline.h"
#include "ucm/lib/rte/sys/service.h"
#include "ucm/lib/mem/object_pool_synced.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class Service final : public app::Service, virtual protected ucm::mock::Sequence
{
public:
    using pplCache   = mem::ObjectPoolSynced<false, Pipeline>;
    using sysService = rte::sys::Service;
    using PoolsConfig = rte::sys::Service::PoolsConfig;

    using ppl_pointer = pplCache::unique_ptr;

    static void adjust(Config&) noexcept {}

    static Config default_config(const PoolsConfig&) noexcept { return pop<Config>(); }

    explicit Service(const Config&, sysService&) noexcept
        : app::Service("ppl::Service")
    {}

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    const Config& config() const noexcept { return pop<const Config&>(); }

    ppl_pointer ppl_acquire() noexcept { return pop<ppl_pointer>(); }

    static ppl_pointer ppl_nullptr() noexcept
    {
        return pplCache::make_nullptr();
    }

protected:
    bool setup_nolock() noexcept override { return pop<bool>(); }
    bool startoff_nolock() noexcept override { return pop<bool>(); }
    bool shutdown_nolock() noexcept override { return pop<bool>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__SERVICE_H_
