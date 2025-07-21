//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/exm/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_exm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__PROXY_IMPL_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__PROXY_IMPL_H_

#include <cstdint>
#include <memory>
#include "ucm/lib/fun/string.h"

#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"
#include "ucm/lib/rte/exm/proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace exm {

/// @brief EXM Proxy implementation.
///

class ProxyImpl : public lib::rte::exm::Proxy,
                  virtual protected ucm::mock::Sequence
{

public:
    virtual ~ProxyImpl() = default;

    explicit ProxyImpl() = default;

    ProxyImpl(ProxyImpl&&)      = default;
    ProxyImpl(ProxyImpl const&) = delete;

    ProxyImpl& operator=(ProxyImpl&&)      = default;
    ProxyImpl& operator=(ProxyImpl const&) = delete;

    /// @brief Start EXM IPC Client
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  Success or failure
    ///          - TRUE : EXM IPC Client started successfully
    ///          - FALSE : EXM IPC Client failed to start
    bool startoff() noexcept override { return true; }

    /// @brief Shutdown EXM IPC Client
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return  Success or failure
    ///          - TRUE : EXM IPC Client terminated successfully
    ///          - FALSE : EXM IPC Client failed to terminate
    bool shutdown() noexcept override { return true; }

    /// @brief Send IPC message of App action for SWC and
    ///        check IPC response
    /// @param [IN] Application action of type :lib::rte::exm::AppAction
    ///             SWC name of type : ucm::lib::fun::string
    /// @param [OUT] None
    /// @return  IPC interaction Success or failure
    ///          - TRUE : IPC result Successful
    ///          - FALSE : IPC result failed
    bool app_action(lib::rte::exm::AppAction, lib::rte::exm::VerifyState,
                    const ucm::lib::fun::string&) noexcept override
    {
        return true;
    }

    bool notify_startoff() noexcept { return pop<bool>(); }

    bool notify_shutdown() noexcept { return pop<bool>(); }

    bool notify_running() noexcept { return pop<bool>(); }

private:

protected:
    //std::unique_ptr<bosch::vrte::exm::ucm::ipc::EXM_Client> exm_client_{};
};

}  // namespace exm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_EXM__PROXY_IMPL_H_
