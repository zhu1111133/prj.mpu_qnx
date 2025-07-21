//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/app/core_context/ucm/lib/app/core_context.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_APP__CORE_CONTEXT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_APP__CORE_CONTEXT_H_

#include <memory>
#include <cstddef>

#include "ucm/mock/sequence.h"

#include "ucm/lib/cfg/service.h"
#include "ucm/lib/rte/sys/service.h"
#include "ucm/lib/rte/com/service.h"
#include "ucm/lib/rte/stm/service.h"
#include "ucm/lib/rte/exm/service.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/dbs/service.h"
#include "ucm/lib/swc/service.h"
#include "ucm/lib/arc/service.h"
#include "ucm/lib/ppl/service.h"
#include "ucm/lib/upd/service.h"
#include "ucm/lib/fsm/service.h"
#include "ucm/lib/fun/abort.h"
#include "ucm/lib/rte/stm/ucm_state.h"
#include "ucm/lib/pkg/mnf/service.h"
#include "ucm/lib/pkg/bin/service.h"
#include "ucm/lib/dev/memory_layout.h"
#include "ucm/lib/dev/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class CoreContext final : virtual protected ucm::mock::Sequence
{
    static std::unique_ptr<CoreContext>& instance() noexcept
    {
        static std::unique_ptr<CoreContext> instance_;
        return instance_;
    }

    explicit CoreContext() noexcept
        : cfg_service_{}
        , sys_service_{cfg_service_}
        , com_service_{}
        , stm_service_{}
        , exm_service_{}
        , sec_service_{}
        , dbs_service_{cfg_service_}
        , fsm_service_{dbs_service_}
        , ppl_service_{ppl::Config{}, sys_service_}
        , arc_service_{}
        , sdb_service_{sec_service_}
        , mnf_service_{}
        , swc_service_{}
        , swp_service_{}
        , upd_service_{}
        , dev_service_{}
    {}

public:
    // Fundamental services
    using cfgService = cfg::Service;
    using sysService = rte::sys::Service;

    // Foreign services
    using comService = rte::com::Service;
    using stmService = rte::stm::Service;
    using exmService = rte::exm::Service;
    using secService = rte::sec::Service;

    // Internal services
    using pplService = ppl::Service;
    using arcService = arc::Service;
    using dbsService = dbs::Service;
    using fsmService = fsm::Service;
    using swcService = swc::Service;
    using updService = upd::Service;
    using sdbService = swc::db::Service;
    using mnfService = pkg::mnf::Service;
    using swpService = pkg::bin::Service;
    using devService = dev::Service;

    static CoreContext& create() noexcept
    {
        instance().reset(new CoreContext());
        return *instance();
    }

    static CoreContext& get() noexcept { return *instance(); }

    static void destroy() noexcept { instance().reset(); }

    CoreContext(CoreContext&&)      = delete;
    CoreContext(CoreContext const&) = delete;

    CoreContext& operator=(CoreContext&&)      = delete;
    CoreContext& operator=(CoreContext const&) = delete;

    ~CoreContext() = default;

    // Fundamental services
    cfg::Table& config() noexcept;
    cfgService& cfg_service() noexcept;
    sysService& sys_service() noexcept;

    // Foreign services
    comService& com_service() noexcept;
    stmService& stm_service() noexcept;
    exmService& exm_service() noexcept;
    secService& sec_service() noexcept;

    // Internal services
    pplService& ppl_service() noexcept;
    arcService& arc_service() noexcept;
    dbsService& dbs_service() noexcept;
    fsmService& fsm_service() noexcept;
    sdbService& sdb_service() noexcept;
    swcService& swc_service() noexcept;
    mnfService& mnf_service() noexcept;
    swpService& swp_service() noexcept;
    updService& upd_service() noexcept;
    devService& dev_service() noexcept;

    auto& ucm_state() noexcept;

    auto& memory_layout() noexcept;
    auto& mkdev_registry() noexcept;

private:
    // Fundamental services
    cfgService cfg_service_;
    sysService sys_service_;

    // Foreign services
    comService com_service_;
    stmService stm_service_;
    exmService exm_service_;
    secService sec_service_;

    // Internal services
    dbsService dbs_service_;
    fsmService fsm_service_;
    pplService ppl_service_;
    arcService arc_service_;
    sdbService sdb_service_;
    mnfService mnf_service_;
    swcService swc_service_;
    swpService swp_service_;
    updService upd_service_;
    devService dev_service_;

    rte::stm::UCM_State ucm_state_{};
    dev::MemoryLayout memory_layout_{};
};

inline cfg::Table& CoreContext::config() noexcept
{
    return cfg_service_.table();
}

inline cfg::Service& CoreContext::cfg_service() noexcept
{
    return cfg_service_;
}

inline rte::sys::Service& CoreContext::sys_service() noexcept
{
    return sys_service_;
}

inline rte::com::Service& CoreContext::com_service() noexcept
{
    return com_service_;
}

inline rte::stm::Service& CoreContext::stm_service() noexcept
{
    return stm_service_;
}

inline rte::exm::Service& CoreContext::exm_service() noexcept
{
    return exm_service_;
}

inline rte::sec::Service& CoreContext::sec_service() noexcept
{
    return sec_service_;
}

inline ppl::Service& CoreContext::ppl_service() noexcept
{
    return ppl_service_;
}

inline arc::Service& CoreContext::arc_service() noexcept
{
    return arc_service_;
}

inline dbs::Service& CoreContext::dbs_service() noexcept
{
    return dbs_service_;
}

inline fsm::Service& CoreContext::fsm_service() noexcept
{
    return fsm_service_;
}

inline swc::db::Service& CoreContext::sdb_service() noexcept
{
    return sdb_service_;
}

inline swc::Service& CoreContext::swc_service() noexcept
{
    return swc_service_;
}

inline pkg::mnf::Service& CoreContext::mnf_service() noexcept
{
    return mnf_service_;
}

inline pkg::bin::Service& CoreContext::swp_service() noexcept
{
    return swp_service_;
}

inline upd::Service& CoreContext::upd_service() noexcept
{
    return upd_service_;
}

inline auto& CoreContext::ucm_state() noexcept
{
    return ucm_state_;
}

inline auto& CoreContext::memory_layout() noexcept
{
    return memory_layout_;
}

inline dev::Service& CoreContext::dev_service() noexcept
{
    return dev_service_;
}

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_CORE_CONTEXT_H_
