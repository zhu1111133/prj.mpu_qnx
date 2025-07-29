/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_CLIENT_FIRE_AND_FORGET_HPP
#define PIPC_RPC_MOCK_CLIENT_FIRE_AND_FORGET_HPP

#include "Mock_ClientBase.hpp"
#include "pipc/rpc/RequestId.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/session/ProviderId.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
template<typename TRequest>
class Mock_ClientFireAndForget : public Mock_ClientBase
{
public:
    Mock_ClientFireAndForget(const session::ProviderId&, rte::IRuntime&)
    {
    }

    MOCK_METHOD1_T(sendRequest, ReturnCode(const TRequest&));
    MOCK_METHOD2_T(sendRequest, ReturnCode(const TRequest&, pipc::utils::NoLock));
    MOCK_METHOD0_T(getProviderId, session::ProviderId&());
};

template<>
class Mock_ClientFireAndForget<void> : public Mock_ClientBase
{
public:
    Mock_ClientFireAndForget(const session::ProviderId&, rte::IRuntime&)
    {
    }

    MOCK_METHOD0_T(sendRequest, ReturnCode());
    MOCK_METHOD1_T(sendRequest, ReturnCode(pipc::utils::NoLock));
    MOCK_METHOD0_T(getProviderId, session::ProviderId&());
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_CLIENT_MOCK_FIRE_AND_FORGET_HPP
