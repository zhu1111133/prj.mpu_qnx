//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/app/rte/stm/proxy_impl/ucm/app/stm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_rte_stm

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_STM__PROXY_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_STM__PROXY_IMPL_H_

#include "ucm/lib/fun/string.h"

#include "ucm/lib/rte/stm/proxy.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace stm {

class ProxyImpl : public lib::rte::stm::Proxy,
                  virtual protected ucm::mock::Sequence
{
public:
    explicit ProxyImpl() = default;

    ProxyImpl(ProxyImpl&&)      = default;
    ProxyImpl(ProxyImpl const&) = default;

    ProxyImpl& operator=(ProxyImpl&&)      = default;
    ProxyImpl& operator=(ProxyImpl const&) = default;

    virtual ~ProxyImpl() = default;

    bool startoff() noexcept override { return pop<bool>(); }

    bool shutdown() noexcept override { return pop<bool>(); }

    lib::err::Error reset_machine() noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error update_enter() noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error update_leave() noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error fg_verify(
        const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&) noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error fg_activate(
        const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&) noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error fg_rollback(
        const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&) noexcept override
    {
        return pop<lib::err::Error>();
    }
};

}  // namespace stm
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_STM__PROXY_IMPL_H_
