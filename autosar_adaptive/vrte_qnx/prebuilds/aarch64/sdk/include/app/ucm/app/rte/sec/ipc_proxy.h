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

/// @file         ucm/app/rte/sec/ipc_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__IPC_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__IPC_PROXY_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/ipc_proxy.h"

/// @addtogroup bosch_vrte_ucm_app_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

/// @class IPC_Proxy
/// @ingroup bosch_vrte_ucm_app_rte_sec
/// @brief Default security proxy implementation.
///

class IPC_Proxy : public lib::rte::sec::IPC_Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_sec__Proxy, CTor);
#endif

public:
    virtual ~IPC_Proxy() = default;

    explicit IPC_Proxy() = default;

    IPC_Proxy(IPC_Proxy&&)      = default;
    IPC_Proxy(IPC_Proxy const&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    IPC_Proxy& operator=(IPC_Proxy&&)      = default;
    IPC_Proxy& operator=(IPC_Proxy const&) = default;

    bool startoff() noexcept override;

    bool shutdown() noexcept override;

    bool app_action(lib::rte::sec::AppAction,
                    lib::rte::sec::VerifyState verify_state,
                    const ucm::lib::fun::string&) noexcept override;
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__IPC_PROXY_H_
