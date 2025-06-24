//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/stm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_stm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__PROXY_IMPL_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__PROXY_IMPL_H_

#include <memory>
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

#include "ucm/mock/sequence.h"

#include "ucm/lib/rte/stm/proxy.h"
#include "ucm/vrte/rte/stm/ara_proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

/// @brief Implementation of STM Proxy API for VRTE STM
class ProxyImpl : public lib::rte::stm::Proxy,
                  virtual protected ucm::mock::Sequence
{

public:
    explicit ProxyImpl(lib::cfg::Service&) { (void)pop<lib::cfg::Service&>(); };

    ProxyImpl(ProxyImpl&&)      = delete;
    ProxyImpl(ProxyImpl const&) = delete;

    ProxyImpl& operator=(ProxyImpl&&)      = delete;
    ProxyImpl& operator=(ProxyImpl const&) = delete;

    virtual ~ProxyImpl() = default;

    /// @brief Subscribe to the STM service and start using it.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return true on success, false otherwise
    bool startoff() noexcept override { return true; }

    /// @brief Un-subscribe to the STM service and stop using it.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  true on success, false otherwise
    bool shutdown() noexcept override { return true; }

    /// @brief Instruct STM to reset the machine.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error reset_machine() noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Instruct STM to enter update state.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error update_enter() noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Instruct STM to leave update state.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error update_leave() noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Request STM to put the listed entries in verify state.
    /// @param  [IN] fg_list List of FGs to be transitioned
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error fg_verify(
        const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&) noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Request STM to put the listed entries in activate state.
    /// @param [IN] fg_list List of FGs to be transitioned
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error fg_activate(
        const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&) noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Request STM to put the listed entries in rollback state.
    /// @param [IN] fg_list List of FGs to be transitioned
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error fg_rollback(
        const ucm::lib::fun::vector<lib::rte::stm::FG_Ident>&) noexcept override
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

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__PROXY_IMPL_H_
