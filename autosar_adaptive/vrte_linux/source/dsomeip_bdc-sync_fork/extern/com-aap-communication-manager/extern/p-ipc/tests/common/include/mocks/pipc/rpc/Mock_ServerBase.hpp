/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_SERVERBASE_HPP
#define PIPC_RPC_MOCK_SERVERBASE_HPP

// Mocks
#include "mocks/pipc/rte/Mock_Provider.hpp"

// Regular Includes
#include "pipc/ReturnCode.hpp"
#include "pipc/rpc/ExecutorSelector.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/utils/Command.hpp"

#include <gmock/gmock.h>
#include <mutex>

namespace pipc
{
namespace rpc
{
namespace mock
{
template<size_t NUsers             = PIPC_MAX_SRVR_USERS,
         typename TServerPtpLayer  = utils::Placeholder,
         typename TServerPtmpLayer = utils::Placeholder>
class Mock_ServerBase : public rte::mock::Mock_Provider<NUsers, TServerPtpLayer, TServerPtmpLayer>
{
public:
    using RequestReceivedCmd = utils::Command<void*, void(void*)>;

    // TODO: Called in constructors
    // MOCK_METHOD1_T(registerRequestReceivedCbk, ReturnCode(RequestReceivedCmd));
    ReturnCode registerRequestReceivedCbk(RequestReceivedCmd cbk)
    {
        requestReceivedCbk = cbk;
        return ReturnCode::kOk;
    }

    template<typename... TArgs>
    void overrideCmdOnDisconnect(TArgs&&...)
    {
        overrideCmdOnDisconnect();
    }
    // TODO: Called in constructors
    // MOCK_METHOD0_T(overrideCmdOnDisconnect, void());
    void overrideCmdOnDisconnect()
    {
    }

    // Used for calling registered commands
    RequestReceivedCmd requestReceivedCbk;
};
} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_SERVERBASE_HPP
