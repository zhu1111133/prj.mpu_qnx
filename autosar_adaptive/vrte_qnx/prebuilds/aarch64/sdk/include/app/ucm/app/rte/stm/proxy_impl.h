// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/app/rte/stm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_rte_stm

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_STM__PROXY_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_STM__PROXY_IMPL_H_

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/stm/proxy.h"
#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_app_rte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace stm {

/// @class ProxyImpl
/// @ingroup bosch_vrte_ucm_app_rte_stm
/// @brief Provide a dummy implementation of the base class.
/// All methods return success (i.e. either true or no error)
class ProxyImpl : public lib::rte::stm::Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_stm__ProxyImpl, CTor);
#endif

public:
    explicit ProxyImpl() = default;

    ProxyImpl(ProxyImpl&&)      = default;
    ProxyImpl(ProxyImpl const&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    ProxyImpl& operator=(ProxyImpl&&)      = default;
    ProxyImpl& operator=(ProxyImpl const&) = default;

    virtual ~ProxyImpl() = default;

    /// @brief Start the service.
    bool startoff() noexcept override;

    /// @brief Stop the service.
    bool shutdown() noexcept override;

    /// @brief Instruct STM to reset the machine.
    lib::err::Error reset_machine() noexcept override;

    /// @brief Instruct STM to enter update state.
    lib::err::Error update_enter() noexcept override;

    /// @brief Instruct STM to leave update state.
    lib::err::Error update_leave() noexcept override;

    /// @brief Request STM to put the listed entries in verify state.
    /// @param fg_list List of FGs to be transitioned
    lib::err::Error
    fg_verify(const lib::fun::vector<lib::rte::stm::FG_Ident>& fg_list) noexcept
        override;

    /// @brief Request STM to put the listed entries in activate state.
    /// @param fg_list List of FGs to be transitioned
    lib::err::Error fg_activate(const lib::fun::vector<lib::rte::stm::FG_Ident>&
                                    fg_list) noexcept override;

    /// @brief Request STM to put the listed entries in rollback state.
    /// @param fg_list List of FGs to be transitioned
    lib::err::Error fg_rollback(const lib::fun::vector<lib::rte::stm::FG_Ident>&
                                    fg_list) noexcept override;
};

}  // namespace stm
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_STM__PROXY_IMPL_H_
