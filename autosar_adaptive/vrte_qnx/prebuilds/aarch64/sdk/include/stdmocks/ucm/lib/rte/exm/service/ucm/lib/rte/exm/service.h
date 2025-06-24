//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/rte/exm/service/ucm/lib/rte/exm/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup  bosch_vrte_ucm_lib_rte_exm

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__SERVICE_H_

#include "ucm/lib/fun/string.h"
#include <memory>
#include <cstdint>

#include "ucm/lib/rte/exm/types.h"
#include "ucm/lib/rte/exm/proxy.h"
#include "ucm/lib/app/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace exm {

class Service : public app::Service, virtual protected ucm::mock::Sequence
{
public:
    explicit Service() : app::Service("exm::Service") {}

    Service(Service&&)      = default;
    Service(const Service&) = default;

    Service& operator=(Service&&)      = default;
    Service& operator=(Service const&) = default;

    ~Service() = default;

    OldError proxy_set(std::unique_ptr<Proxy>&&) noexcept
    {
        return pop<OldError>();
    }

    bool app_action(AppAction, VerifyState, const fun::string&) noexcept
    {
        return pop<bool>();
    }

    bool notify_startoff() noexcept { return pop<bool>(); }
    bool notify_running() noexcept { return pop<bool>(); }
    bool notify_shutdown() noexcept { return pop<bool>(); }

protected:
    bool setup_nolock() noexcept override { return pop<bool>(); }
    bool startoff_nolock() noexcept override { return pop<bool>(); }
    bool shutdown_nolock() noexcept override { return pop<bool>(); }
};

}  // namespace exm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__SERVICE_H_
