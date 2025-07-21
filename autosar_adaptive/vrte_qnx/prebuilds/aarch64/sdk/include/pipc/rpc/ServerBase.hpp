//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_SERVERBASE_HPP
#define PIPC_RPC_SERVERBASE_HPP

#include "ServerPtmpLayer.hpp"
#include "pipc/Config.hpp"
#include "pipc/rte/Provider.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Expect.hpp"

#include <mutex>

namespace pipc
{
namespace rpc
{
/**
 * @brief Base class for all RPC servers.
 *
 * Provides common variables and functions.
 *
 * @todo
 * pendingRequests is a candidate to be moved into this class, as it's
 * used by all inherited servers.
 * Maybe also the executor, revisit the structure when we build the delegates.
 */
template<size_t NUsers             = PIPC_MAX_SRVR_USERS,
         typename TServerPtpLayer  = protocol::DefaultLayer,
         typename TServerPtmpLayer = ServerPtmpLayer>
class ServerBase : public rte::Provider<NUsers, TServerPtpLayer, TServerPtmpLayer>
{
private:
    using BaseClass = rte::Provider<NUsers, TServerPtpLayer, TServerPtmpLayer>;

protected:
    using CmdProcess    = utils::Command<bool(utils::Placeholder&)>;
    using CmdDisconnect = utils::Command<void(utils::Placeholder&, session::SessionId)>;
    using SessionId     = session::SessionId;

    /** @brief Take over the internal constructors of rte::Provider. */
    using BaseClass::BaseClass;

public:
    using RequestReceivedCmd = utils::Command<void(utils::Placeholder&)>;
    /**
     * @brief Register the callback to be called upon request reception.
     *
     * @param callback the callback to be registered.
     * @return ReturnCode tells if a Cbk is already registered or passed callback is registered successfully.
     */
    ReturnCode registerRequestReceivedCbk(RequestReceivedCmd callback)
    {
        ReturnCode ret = ReturnCode::kCallbackAlreadyRegistered;
        if (!requestReceivedCbk_)
        {
            requestReceivedCbk_ = callback;
            ret                 = ReturnCode::kOk;
        }
        return ret;
    }

    /**
     * @brief Function to override useExecutingRequestCnt.
     */
    void setUseExecutingRequestCnt(bool useExecutingRequestCnt)
    {
        useExecutingRequestCnt_ = useExecutingRequestCnt;
    }

protected:
    /**
     * @brief Register the command to be called when a client's disconnect notification is received.
     *
     * Note that a default command is registered by all Server classes, which will handle
     * the removal of all pending requests related to the client.
     * If this command is overridden, the user needs to take care of calling the Server's
     * internal function invalidatePendingRequests(SessionId) manually.
     *
     * @param command the disconnect command to be registered.
     */
    template<typename... TArgs>
    inline void overrideCmdOnDisconnect(CmdDisconnect command)
    {
        this->getAppLayer().registerCmdOnDisconnect(command);
    }

    /**
     * @brief Invalidate all pending requests with the given Session Id.
     *
     * Utility function called by inheriting classes.
     * Variant without locking the mutex.
     *
     * @param pendingRequests The queue with pending requests.
     * @param sessionId The sessionId of the disconnected client.
     */
    template<typename TRequest, typename TQueue>
    void invalidatePendingRequests(TQueue& pendingRequests, SessionId sessionId, utils::NoLock)
    {
        // coverity[autosar_cpp14_a18_5_8_violation] Fixing this warning may cause performance issues and another warning,
        TQueue validReqs;
        TRequest rpcRequest;

        while (pendingRequests.try_pop(rpcRequest) == ReturnCode::kOk)
        {
            // If the rpcRequest's sessionId is not matching the disconnected client sessionId then keep it
            if (rpcRequest.sessionId != sessionId)
            {
                // return value ignored: validReqs is the same type as pendingRequest and thus cannot be full
                static_cast<void>(validReqs.try_emplace(rpcRequest));
            }
            else
            {
                pendingRequestCnt_--;
            }
        }
        // Move back all valid requests to the pendingRequests queue
        while (!validReqs.empty())
        {
            TRequest validPending_rpcRequest;
            // return value ignored: validReqs cannot be empty, due to while() condition
            static_cast<void>(validReqs.try_pop(validPending_rpcRequest));
            // return value ignored: pendingRequests cannot be full, since it had been emptied earlier
            static_cast<void>(pendingRequests.try_emplace(validPending_rpcRequest));
        }
    }

    /** @brief Callback function called upon Request Reception - gives the command to process the next request. */
    RequestReceivedCmd requestReceivedCbk_{};
    /** @brief Counter for the pending requests. */
    std::atomic<size_t> pendingRequestCnt_{0U};
    /** @brief Counter for the methods in execution. */
    std::atomic<size_t> executingRequestCnt_{0U};
    /** @brief Flag to determine if the executingRequestCnt_ shall be used. */
    bool useExecutingRequestCnt_{true};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_SERVERBASE_HPP
