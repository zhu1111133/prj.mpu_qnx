/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
    using ReplyReceivedCbk = utils::Command<void*, void(void*, SamplePtrReply&&, RequestId)>;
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
    using ReplyReceivedCbk = utils::Command<void*, void(void*, SamplePtrReply&&, RequestId)>;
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
    using ReplyReceivedCbk = utils::Command<void*, void(void*, const utils::Optional<void>&, RequestId)>;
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
