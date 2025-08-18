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

/// @file         ucm/vrte/sec/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_sec

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__IPC_PROXY_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__IPC_PROXY_H_

#include <cstdint>
#include <memory>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"
#include "ucm/lib/rte/sec/ipc_proxy.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

/// @brief SEC proxy implementation.
///

class IPC_Proxy final : public lib::rte::sec::IPC_Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_sec__Proxy, CTor);
#endif

    static constexpr const char* sec_pipc_id{"UCMS_IPC_SEC_SOCKET"};

public:
    virtual ~IPC_Proxy() = default;

    explicit IPC_Proxy() = default;

    IPC_Proxy(IPC_Proxy&&)      = default;
    IPC_Proxy(IPC_Proxy const&) = delete;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    IPC_Proxy& operator=(IPC_Proxy&&)      = default;
    IPC_Proxy& operator=(IPC_Proxy const&) = delete;

    /// @brief Start SEC IPC Client
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  Success or failure
    ///          - TRUE : SEC IPC Client started successfully
    ///          - FALSE : SEC IPC Client failed to start
    bool startoff() noexcept override;

    /// @brief Shutdown SEC IPC Client
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  Success or failure
    ///          - TRUE : SEC IPC Client terminated successfully
    ///          - FALSE : SEC IPC Client failed to terminate
    bool shutdown() noexcept override;

    /// @brief Send IPC message of App action for SWC and
    ///        check IPC response
    /// @param [IN] Application action of type :lib::sec::AppAction
    ///             SWC name of type : ucm::lib::fun::string
    /// @param [OUT] None
    /// @return  IPC interaction Success or failure
    ///          - TRUE : IPC result Successful
    ///          - FALSE : IPC result failed
    bool app_action(lib::rte::sec::AppAction,
                    lib::rte::sec::VerifyState verify_state,
                    const ucm::lib::fun::string&) noexcept override;

private:

protected:
    std::unique_ptr<bosch::vrte::ucm::ipc::IPC_Client> ipc_client_{};
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_SEC__IPC_PROXY_H_
