/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_CLIENT_HPP
#define PIPC_RPC_MOCK_CLIENT_HPP

#include "Mock_ClientBase.hpp"
#include "pipc/rpc/RequestId.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Optional.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace rpc
{
namespace mock
{
template<typename TReply = void, typename TRequest = void>
class Mock_Client : public Mock_ClientBase
{
public:
    using ReplyReceivedCbk = utils::Command<void*, void(void*, const utils::Optional<void>&, RequestId)>;
    Mock_Client(const session::ProviderId&, const ReplyReceivedCbk& replyReceivedCbk, rte::IRuntime&)
        : storedCbk(replyReceivedCbk)
    {
    }
    MOCK_METHOD1_T(sendRequest, ReturnCode(RequestId&));
    MOCK_METHOD2_T(sendRequest, ReturnCode(RequestId&, utils::NoLock));

    const ReplyReceivedCbk& storedCbk;
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_CLIENT_HPP
