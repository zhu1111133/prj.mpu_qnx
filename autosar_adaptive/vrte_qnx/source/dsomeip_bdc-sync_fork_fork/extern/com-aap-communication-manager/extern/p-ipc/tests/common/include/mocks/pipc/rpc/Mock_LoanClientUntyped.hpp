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

#ifndef PIPC_RPC_MOCK_LOAN_CLIENT_UNTYPED_HPP
#define PIPC_RPC_MOCK_LOAN_CLIENT_UNTYPED_HPP

#include "Mock_ClientBase.hpp"
#include "pipc/loan/SamplePtr.hpp"
#include "pipc/loan/ClientConfiguration.hpp"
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
    using ServerAvailabilityCmd = utils::Command<void(utils::Placeholder&, bool)>;
    using PipcClientConfig      = pipc::loan::ClientConfiguration;
    // CbkSelector is needed for ReplyReceivedCbk with a void reply.
    // C++14 doesn't allow explicit template specialization in a class, the fake parameter is a needed workaround.
    template<bool B, typename fake = void>
    struct CbkSelector
    {
        using Callback = utils::Command<void(utils::Placeholder&, SamplePtr&&, RequestId, bool)>;
    };
    template<typename fake>
    struct CbkSelector<true, fake>
    {
        using Callback = utils::Command<void(utils::Placeholder&, const utils::Optional<void>&, RequestId, bool)>;
    };
    using ReplyReceivedCbk = typename CbkSelector<VoidReply>::Callback;

    Mock_LoanClientUntyped(const session::ProviderId&,
                           const ReplyReceivedCbk& replyReceivedCbk,
                           rte::IRuntime&,
                           const PipcClientConfig&,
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
