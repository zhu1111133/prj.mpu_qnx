// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/vrte/rte/exm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_rte_exm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__PROXY_IMPL_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__PROXY_IMPL_H_

#include <cstdint>
#include <memory>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"
#include "ucm/lib/rte/exm/proxy.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_exm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace exm {

/// @brief EXM Proxy implementation.
///

class ProxyImpl : public lib::rte::exm::Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_exm__Proxy, CTor);
    FRIEND_TEST(Test_ucm_vrte_exm_proxy_impl, notify_startoff_1);
#endif
    // RULECHECKER_comment(2, 1, check_single_use_pod_variable, "AZB-67010 - The constexpr variable and does not increase program computations", false);
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr const char* exm_pipc_id{"UCMS_IPC_EXM_SOCKET"};

public:
    virtual ~ProxyImpl() = default;

    explicit ProxyImpl() = default;

    ProxyImpl(ProxyImpl&&)      = default;
    ProxyImpl(ProxyImpl const&) = delete;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    ProxyImpl& operator=(ProxyImpl&&)      = default;
    ProxyImpl& operator=(ProxyImpl const&) = delete;

    /// @brief Start EXM IPC Client
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  Success or failure
    ///          - TRUE : EXM IPC Client started successfully
    ///          - FALSE : EXM IPC Client failed to start
    bool startoff() noexcept override;

    /// @brief Shutdown EXM IPC Client
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  Success or failure
    ///          - TRUE : EXM IPC Client terminated successfully
    ///          - FALSE : EXM IPC Client failed to terminate
    bool shutdown() noexcept override;

    /// @brief Send IPC message of App action for SWC and
    ///        check IPC response
    /// @param [IN] Application action of type :lib::rte::exm::AppAction
    ///             SWC name of type : ucm::lib::fun::string
    /// @param [OUT] None
    /// @return  IPC interaction Success or failure
    ///          - TRUE : IPC result Successful
    ///          - FALSE : IPC result failed
    bool app_action(lib::rte::exm::AppAction, lib::rte::exm::VerifyState,
                    const ucm::lib::fun::string&) noexcept override;

    bool notify_startoff() noexcept override;

    bool notify_running() noexcept override;

    bool notify_shutdown() noexcept override;

private:

protected:
    std::unique_ptr<bosch::vrte::ucm::ipc::IPC_Client> ipc_client_{};
};

}  // namespace exm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__PROXY_IMPL_H_
