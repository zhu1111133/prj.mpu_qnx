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

/// @file         ucm/app/rte/com/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_com

#ifndef UCM_AAP_LIBRARY__UCM_APP_COM__PROXY_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_APP_COM__PROXY_IMPL_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/com/proxy.h"

/// @addtogroup bosch_vrte_ucm_app_com
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace com {

/// @class ProxyImpl
/// @ingroup bosch_vrte_ucm_app_com
/// @brief Provide default com proxy implementation.
/// All methods return success (i.e. either true or no error)
class ProxyImpl final : public lib::rte::com::Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_com__ProxyImpl, Ctor);
#endif

public:
    explicit ProxyImpl()                   = default;

    ProxyImpl(ProxyImpl&&)                 = default;
    ProxyImpl(ProxyImpl const&)            = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    ProxyImpl& operator=(ProxyImpl&&)      = default;
    ProxyImpl& operator=(ProxyImpl const&) = default;

    ~ProxyImpl()                           = default;

    /// @brief Start the service.
    bool startoff() noexcept override;

    /// @brief Stop the service.
    bool shutdown() noexcept override;
};

}  // namespace com
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_COM__PROXY_IMPL_H_
