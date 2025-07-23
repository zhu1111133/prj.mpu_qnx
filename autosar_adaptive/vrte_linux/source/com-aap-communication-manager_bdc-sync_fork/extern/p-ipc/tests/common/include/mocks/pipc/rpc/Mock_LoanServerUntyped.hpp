/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RPC_MOCK_LOANSERVERUNTYPED_HPP
#define PIPC_RPC_MOCK_LOANSERVERUNTYPED_HPP

#include "Mock_LoanServerBase.hpp"
#include "pipc/rpc/ExecutorSelector.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
template<bool VoidReply = false, bool VoidRequest = false, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class Mock_LoanServerUntyped : public Mock_LoanServerBase<RpcRequestsQueueSize>
{
public:
    using BaseClass = Mock_LoanServerBase<RpcRequestsQueueSize>;
    using Executor  = typename GenericExecutorSelector<VoidReply, VoidRequest>::Executor;

    Mock_LoanServerUntyped()
    {
        EXPECT_CALL(*this, registerExecutor).Times(testing::AnyNumber());
    }

    MOCK_METHOD1_T(registerExecutor, ReturnCode(Executor));
    MOCK_METHOD0_T(processNextRequest, bool());
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOANSERVERUNTYPED_HPP
