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

#ifndef PIPC_RPC_MOCK_LOANSERVERFIREANDFORGETUNTYPED_HPP
#define PIPC_RPC_MOCK_LOANSERVERFIREANDFORGETUNTYPED_HPP

#include "Mock_LoanServerUntyped.hpp"
#include "pipc/loan/ServerConfiguration.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
template<size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class Mock_LoanServerFireAndForgetUntyped : public testing::NiceMock<Mock_LoanServerUntyped<true, false, RpcRequestsQueueSize>>
{
    using PipcServerConfig      = pipc::loan::ServerConfiguration;
public:
    Mock_LoanServerFireAndForgetUntyped(session::ProviderId, rte::IRuntime&, const PipcServerConfig&)
    {
    }
    MOCK_METHOD0_T(processNextRequest, bool());
    MOCK_METHOD1_T(processNextRequest, bool(pipc::utils::NoLock));
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOANSERVERFIREANDFORGETUNTYPED_HPP
