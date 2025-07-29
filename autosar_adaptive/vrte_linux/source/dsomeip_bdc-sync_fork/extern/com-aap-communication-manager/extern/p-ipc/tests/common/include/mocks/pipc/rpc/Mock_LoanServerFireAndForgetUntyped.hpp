/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_LOANSERVERFIREANDFORGETUNTYPED_HPP
#define PIPC_RPC_MOCK_LOANSERVERFIREANDFORGETUNTYPED_HPP

#include "Mock_LoanServerUntyped.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
template<size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class Mock_LoanServerFireAndForgetUntyped : public testing::NiceMock<Mock_LoanServerUntyped<true, false, RpcRequestsQueueSize>>
{
public:
    Mock_LoanServerFireAndForgetUntyped(session::ProviderId, rte::IRuntime&, size_t)
    {
    }
    MOCK_METHOD0_T(processNextRequest, bool());
    MOCK_METHOD1_T(processNextRequest, bool(pipc::utils::NoLock));
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOANSERVERFIREANDFORGETUNTYPED_HPP
