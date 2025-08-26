//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_MOCK_SERVER_FIRE_AND_FORGET_HPP
#define PIPC_RPC_MOCK_SERVER_FIRE_AND_FORGET_HPP

#include "Mock_ServerBase.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace rpc
{
namespace mock
{
template<typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class Mock_ServerFireAndForget : public Mock_ServerBase<>
{
public:
    using Executor           = typename ExecutorSelector<void, TRequest>::Executor;
    using RequestReceivedCmd = utils::Command<void(utils::Placeholder&)>;
    Mock_ServerFireAndForget(session::ProviderId, rte::IRuntime&)
    {
    }

    // TODO: Called in constructors
    // MOCK_METHOD1_T(registerExecutor, ReturnCode(Executor));
    ReturnCode registerExecutor(Executor executor)
    {
        registeredExecutor = executor;
        return ReturnCode::kOk;
    }

    MOCK_METHOD0_T(processNextRequest, bool());
    MOCK_METHOD1_T(processNextRequest, bool(pipc::utils::NoLock));

    Executor registeredExecutor;
};
} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_SERVER_FIRE_AND_FORGET_HPP
