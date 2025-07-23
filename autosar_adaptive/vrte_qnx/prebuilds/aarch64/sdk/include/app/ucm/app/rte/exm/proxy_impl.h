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

/// @file         ucm/app/rte/exm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_rte_exm

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_EXM__PROXY_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_EXM__PROXY_IMPL_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/exm/proxy.h"

/// @addtogroup bosch_vrte_ucm_app_exm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace exm {

/// @class ProxyImpl
/// @ingroup bosch_vrte_ucm_app_exm
/// @brief Provide default exm proxy implementation.
/// All methods return success (i.e. either true or no error)
class ProxyImpl : public lib::rte::exm::Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_exm__ProxyImpl, CTor);
#endif

public:
    virtual ~ProxyImpl() = default;

    explicit ProxyImpl() = default;

    ProxyImpl(ProxyImpl&&)      = default;
    ProxyImpl(ProxyImpl const&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    ProxyImpl& operator=(ProxyImpl&&)      = default;
    ProxyImpl& operator=(ProxyImpl const&) = default;

    /// @brief Start the service.
    bool startoff() noexcept override;

    /// @brief Stop the service.
    bool shutdown() noexcept override;

    bool app_action(lib::rte::exm::AppAction,
                    lib::rte::exm::VerifyState verify_state,
                    const ucm::lib::fun::string&) noexcept override;

    bool notify_startoff() noexcept override;

    bool notify_shutdown() noexcept override;

    bool notify_running() noexcept override;
};

}  // namespace exm
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_EXM__PROXY_IMPL_H_
