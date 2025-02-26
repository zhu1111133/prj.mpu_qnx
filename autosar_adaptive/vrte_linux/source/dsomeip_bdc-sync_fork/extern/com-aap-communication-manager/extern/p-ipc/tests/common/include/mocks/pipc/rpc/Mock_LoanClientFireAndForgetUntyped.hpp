/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_LOAN_CLIENT_FIRE_AND_FORGET_UNTYPED_HPP
#define PIPC_RPC_MOCK_LOAN_CLIENT_FIRE_AND_FORGET_UNTYPED_HPP

#include "Mock_ClientBase.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/SamplePtr.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/session/ProviderId.hpp"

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
    Mock_LoanClientFireAndForgetUntyped(const session::ProviderId&, rte::IRuntime&, size_t)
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
