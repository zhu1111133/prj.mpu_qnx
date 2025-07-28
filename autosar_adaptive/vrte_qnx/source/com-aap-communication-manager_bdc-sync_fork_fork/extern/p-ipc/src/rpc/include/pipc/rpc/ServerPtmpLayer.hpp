//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_SERVERPTMPLAYER_HPP
#define PIPC_RPC_SERVERPTMPLAYER_HPP

#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/session/SessionId.hpp"
#include "pipc/utils/Command.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Ptmp Layer for a Server.
 *
 * Incoming notification to the server's endpoint are checked by this layer
 * If a client reported StateChange::kInvalid (disconnected) this layer
 * invalidates the pending requests of that client
 */
class ServerPtmpLayer : public protocol::DefaultLayer
{
private:
    using SessionId = session::SessionId;
    using Cmd       = utils::Command<void(utils::Placeholder&, SessionId)>;

public:
    /**
     * We need this method because there are onNotifications with different parameters
     */
    template<size_t NLayer, typename TPtmpEndpoint>
    static constexpr void onNotification(TPtmpEndpoint& endpoint, StateChange change)
    {
        protocol::ForwardNotification<NLayer>(endpoint, change);
    }

    /**
     * Process notifications from:
     *  - Provider Endpoint disconnect
     *  - Provider Ptmp Layer received messages
     * If this version of onNotification is called with StateChange::kInvalid, then the client must be disconnected
     */
    template<size_t NLayer,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    // template<size_t NLayer, typename TPtmpEndpoint, typename TPtpEndpoint>
    inline void onNotification(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                               StateChange change,
                               protocol::PtpEndpoint<T0, T1, T2, T3>& client)
    {
        if (change == StateChange::kInvalid)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_DEBUG() << "Receive disconnect notification from RPC Client " ;
            // clang-format on
            cmdOnDisconnect_(endpoint.idx(client));
        }
    }

    /**
     * @brief Register the command to be called when a client's disconnect notification is received.
     *
     * @param command the disconnect command to be registered.
     */
    template<typename... TArgs>
    inline void registerCmdOnDisconnect(Cmd& command)
    {
        cmdOnDisconnect_.set(command);
    }

protected:
    Cmd cmdOnDisconnect_{};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_SERVERPTMPLAYER_HPP
