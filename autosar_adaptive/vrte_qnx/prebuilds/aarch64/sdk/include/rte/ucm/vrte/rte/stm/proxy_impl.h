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

/// @file         ucm/vrte/rte/stm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_stm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__PROXY_IMPL_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__PROXY_IMPL_H_

#include <memory>
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/stm/proxy.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/vrte/rte/stm/ara_proxy.h"

/// @addtogroup bosch_vrte_ucm_vrte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

/// @brief Implementation of STM Proxy API for VRTE STM
class ProxyImpl : public lib::rte::stm::Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, CTor);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, Startoff);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, Shutdown);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, ResetMachine);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, UpdateEnter);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, UpdateLeave);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, FG_Verify);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, FG_Activate);
    FRIEND_TEST(Test__ucm_vrte_stm__ProxyImpl, FG_Rollback);
#endif

public:
    explicit ProxyImpl(lib::cfg::Service& cfg);

    ProxyImpl(ProxyImpl&&)      = delete;
    ProxyImpl(ProxyImpl const&) = delete;

    ProxyImpl& operator=(ProxyImpl&&)      = delete;
    ProxyImpl& operator=(ProxyImpl const&) = delete;

    virtual ~ProxyImpl() = default;

    /// @brief Subscribe to the STM service and start using it.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return true on success, false otherwise
    bool startoff() noexcept override;

    /// @brief Un-subscribe to the STM service and stop using it.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  true on success, false otherwise
    bool shutdown() noexcept override;

    /// @brief Instruct STM to reset the machine.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error reset_machine() noexcept override;

    /// @brief Instruct STM to enter update state.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error update_enter() noexcept override;

    /// @brief Instruct STM to leave update state.
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error update_leave() noexcept override;

    /// @brief Request STM to put the listed entries in verify state.
    /// @param  [IN] fg_list List of FGs to be transitioned
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error
    fg_verify(const lib::fun::vector<lib::rte::stm::FG_Ident>& fg_list) noexcept
        override;

    /// @brief Request STM to put the listed entries in activate state.
    /// @param [IN] fg_list List of FGs to be transitioned
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error fg_activate(const lib::fun::vector<lib::rte::stm::FG_Ident>&
                                    fg_list) noexcept override;

    /// @brief Request STM to put the listed entries in rollback state.
    /// @param [IN] fg_list List of FGs to be transitioned
    /// @param [OUT] None
    /// @return Success or failure
    lib::err::Error fg_rollback(const lib::fun::vector<lib::rte::stm::FG_Ident>&
                                    fg_list) noexcept override;

private:
    AraProxy aracomif_;  ///< ARA::COM proxy to the service itself

    /// @brief Check for STM service subscription.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return Success or failure
    bool subscription_check() noexcept;
};

}  // namespace stm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__PROXY_IMPL_H_
