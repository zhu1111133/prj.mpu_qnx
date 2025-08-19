//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/app/rte/exm/proxy_impl/ucm/app/rte/exm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_exm

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_EXM__PROXY_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_EXM__PROXY_IMPL_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>

#include "ucm/lib/rte/exm/proxy.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace exm {

class ProxyImpl : public lib::rte::exm::Proxy,
                  virtual protected ucm::mock::Sequence
{
public:
    virtual ~ProxyImpl() = default;

    explicit ProxyImpl() = default;

    ProxyImpl(ProxyImpl&&)      = default;
    ProxyImpl(ProxyImpl const&) = default;

    ProxyImpl& operator=(ProxyImpl&&)      = default;
    ProxyImpl& operator=(ProxyImpl const&) = default;

    bool startoff() noexcept override { return pop<bool>(); }

    bool shutdown() noexcept override { return pop<bool>(); }

    bool app_action(lib::rte::exm::AppAction, lib::rte::exm::VerifyState,
                    const ucm::lib::fun::string&) noexcept override
    {
        return pop<bool>();
    }

    bool notify_startoff() noexcept { return pop<bool>(); }

    bool notify_shutdown() noexcept { return pop<bool>(); }

    bool notify_running() noexcept { return pop<bool>(); }
};

}  // namespace exm
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_EXM__PROXY_IMPL_H_
