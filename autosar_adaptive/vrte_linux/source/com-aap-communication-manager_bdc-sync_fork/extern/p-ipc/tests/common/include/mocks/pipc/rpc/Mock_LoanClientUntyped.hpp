/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_LOAN_CLIENT_UNTYPED_HPP
#define PIPC_RPC_MOCK_LOAN_CLIENT_UNTYPED_HPP

#include "Mock_ClientBase.hpp"
#include "pipc/loan/SamplePtr.hpp"
#include "pipc/rpc/RequestId.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Optional.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <gmock/gmock.h>
#include <stdint.h>

namespace pipc
{
namespace rpc
{
namespace mock
{
template<bool VoidReply = false>
class Mock_LoanClientUntyped : public Mock_ClientBase
{
public:
    using SamplePtr             = loan::SamplePtr<utils::Placeholder>;
    using ServerAvailabilityCmd = utils::Command<void*, void(void*, bool)>;
    // CbkSelector is needed for ReplyReceivedCbk with a void reply.
    // C++14 doesn't allow explicit template specialization in a class, the fake parameter is a needed workaround.
    template<bool B, typename fake = void>
    struct CbkSelector
    {
        using Callback = utils::Command<void*, void(void*, SamplePtr&&, RequestId)>;
    };
    template<typename fake>
    struct CbkSelector<true, fake>
    {
        using Callback = utils::Command<void*, void(void*, const utils::Optional<void>&, RequestId)>;
    };
    using ReplyReceivedCbk = typename CbkSelector<VoidReply>::Callback;

    Mock_LoanClientUntyped(const session::ProviderId&,
                           const ReplyReceivedCbk& replyReceivedCbk,
                           rte::IRuntime&,
                           size_t,
                           size_t = 0UL)
        : storedCbk(replyReceivedCbk)
    {
    }

    MOCK_METHOD2_T(sendRequest, ReturnCode(SamplePtr&&, RequestId&));
    MOCK_METHOD3_T(sendRequest, ReturnCode(SamplePtr&&, RequestId&, utils::NoLock));
    MOCK_METHOD0_T(getProviderId, session::ProviderId&());
    MOCK_METHOD0_T(allocate, SamplePtr());
    MOCK_METHOD0_T(getSlotSize, size_t());
    MOCK_METHOD0_T(MaxSamples, size_t());

    const ReplyReceivedCbk& storedCbk;
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOAN_CLIENT_UNTYPED_HPP
