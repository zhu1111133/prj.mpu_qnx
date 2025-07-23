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

#ifndef PIPC_RPC_MOCK_LOAN_CLIENT_HPP
#define PIPC_RPC_MOCK_LOAN_CLIENT_HPP

#include "Mock_ClientBase.hpp"
#include "pipc/loan/SamplePtr.hpp"
#include "pipc/rpc/RequestId.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/utils/Optional.hpp"

#include <gmock/gmock.h>
#include <stdint.h>

namespace pipc
{
namespace rpc
{
namespace mock
{
// TODO: Refactor the template specializations

template<typename TReply, typename TRequest>
class Mock_LoanClient : public Mock_ClientBase
{
public:
    using SamplePtrReply   = pipc::loan::SamplePtr<TReply>;
    using ReplyReceivedCbk = utils::Command<void(utils::Placeholder&, SamplePtrReply&&, RequestId, bool)>;
    Mock_LoanClient(const session::ProviderId&, const ReplyReceivedCbk& replyReceivedCbk, rte::IRuntime&)
        : storedCbk(replyReceivedCbk)
    {
    }
    MOCK_METHOD2_T(sendRequest, ReturnCode(TRequest, RequestId&));

    const ReplyReceivedCbk& storedCbk;
};

template<typename TReply>
class Mock_LoanClient<TReply, void> : public Mock_ClientBase
{
public:
    using SamplePtrReply   = pipc::loan::SamplePtr<TReply>;
    using ReplyReceivedCbk = utils::Command<void(utils::Placeholder&, SamplePtrReply&&, RequestId, bool)>;
    Mock_LoanClient(const session::ProviderId&, const ReplyReceivedCbk& replyReceivedCbk, rte::IRuntime&)
        : storedCbk(replyReceivedCbk)
    {
    }
    MOCK_METHOD1_T(sendRequest, ReturnCode(RequestId&));
    MOCK_METHOD2_T(sendRequest, ReturnCode(RequestId&, utils::NoLock));
    const ReplyReceivedCbk& storedCbk;
};

template<typename TRequest>
class Mock_LoanClient<void, TRequest> : public Mock_ClientBase
{
public:
    using ReplyReceivedCbk = utils::Command<void(utils::Placeholder&, const utils::Optional<void>&, RequestId, bool)>;
    Mock_LoanClient(const session::ProviderId&, const ReplyReceivedCbk& replyReceivedCbk, rte::IRuntime&)
        : storedCbk(replyReceivedCbk)
    {
    }
    MOCK_METHOD2_T(sendRequest, ReturnCode(TRequest, RequestId&));
    MOCK_METHOD3_T(sendRequest, ReturnCode(TRequest, RequestId&, utils::NoLock));
    const ReplyReceivedCbk& storedCbk;
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOAN_CLIENT_HP
