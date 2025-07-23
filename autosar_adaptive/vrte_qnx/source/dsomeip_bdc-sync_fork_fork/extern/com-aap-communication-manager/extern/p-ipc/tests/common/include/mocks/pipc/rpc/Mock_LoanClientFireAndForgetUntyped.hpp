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

#ifndef PIPC_RPC_MOCK_LOAN_CLIENT_FIRE_AND_FORGET_UNTYPED_HPP
#define PIPC_RPC_MOCK_LOAN_CLIENT_FIRE_AND_FORGET_UNTYPED_HPP

#include "Mock_ClientBase.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/SamplePtr.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/loan/ClientConfiguration.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
template<size_t fakeSize = 12>
class Mock_LoanClientFireAndForgetUntyped : public Mock_ClientBase
{
public:
    using SamplePtr = loan::SamplePtr<utils::Placeholder>;
    using PipcClientConfig = pipc::loan::ClientConfiguration; 
    Mock_LoanClientFireAndForgetUntyped(const session::ProviderId&, rte::IRuntime&, const PipcClientConfig&)
    {
    }

    MOCK_METHOD1_T(sendRequest, ReturnCode(SamplePtr&&));
    MOCK_METHOD2_T(sendRequest, ReturnCode(SamplePtr&&, pipc::utils::NoLock));
    MOCK_METHOD0_T(getProviderId, session::ProviderId&());
    MOCK_METHOD0_T(allocate, SamplePtr());
    MOCK_METHOD0_T(MaxSamples, size_t());
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOAN_CLIENT_FIRE_AND_FORGET_UNTYPED_HPP
