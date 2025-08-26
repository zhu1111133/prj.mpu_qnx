/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
    using RequestReceivedCmd = utils::Command<void*, void(void*)>;
    Mock_ServerFireAndForget(session::ProviderId, rte::IRuntime&)
    {
    }

    // TODO: Called in constructors
    // MOCK_METHOD1_T(registerExecutor, ReturnCode(Executor));
    ReturnCode registerExecutor(Executor)
    {
        return ReturnCode::kOk;
    }

    MOCK_METHOD0_T(processNextRequest, bool());
    MOCK_METHOD1_T(processNextRequest, bool(pipc::utils::NoLock));
};
} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_SERVER_FIRE_AND_FORGET_HPP
