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
        ON_CALL(*this, registerExecutor(testing::_)).WillByDefault(testing::Invoke([this](Executor executor) {
            this->registeredExecutor = executor;
            return ReturnCode::kOk;
        }));
        EXPECT_CALL(*this, registerExecutor).Times(testing::AnyNumber());
    }

    MOCK_METHOD1_T(registerExecutor, ReturnCode(Executor));
    MOCK_METHOD0_T(processNextRequest, bool());

    Executor registeredExecutor;
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOANSERVERUNTYPED_HPP
