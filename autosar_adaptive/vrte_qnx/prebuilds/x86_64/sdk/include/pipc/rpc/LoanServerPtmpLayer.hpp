//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef PIPC_RPC_LOANSERVERPTMPLAYER_HPP
#define PIPC_RPC_LOANSERVERPTMPLAYER_HPP

#include "ServerPtmpLayer.hpp"
#include "pipc/Config.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/Layer.hpp"

#include <cstddef>

namespace pipc
{
namespace rpc
{
/**
 * @brief Ptmp Layer for a LoanServer.
 *
 * Incoming notification to the server's endpoint are checked by this layer
 * If a client reported StateChange::kInvalid (disconnected) this layer
 * invalidates the pending requests of that client
 */
class LoanServerPtmpLayer : public ServerPtmpLayer
{
public:
    /**
     * We need this method because there are onNotifications with different parameters.
     *
     * @todo
     * This method is already available in ServerPtmpLayer, but doesn't get found.
     */
    template<size_t NLayer, typename TPtmpEndpoint>
    static constexpr void onNotification(TPtmpEndpoint& endpoint, StateChange change)
    {
        protocol::ForwardNotification<NLayer>(endpoint, change);
    }

    /**
     * @brief Process notifications from:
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
    inline void onNotification(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                               StateChange change,
                               protocol::PtpEndpoint<T0, T1, T2, T3>& client)
    {
        // Connect notification
        if (change == StateChange::kValid)
        {
            auto& providerId = endpoint.getSessionLayer().getProviderId();
            auto nodeId      = client.getNetworkLayer().getSocket()->getNodeId();
            auto port        = client.getTransportLayer().getDstPort();
            auto path        = providerId.toString(static_cast<uint16_t>(nodeId), port);
            auto& debitor    = client.getAppLayer().getDebitor();
            debitor.init(static_cast<utils::StringView>(path), stride_, sampleSlots_);
            bool success = debitor.openSampleStorage();
            if (!success)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "LoanServerPtmpLayer: Failed to open sample storage " << path ;
                // clang-format on
                // TODO: Deny the connection request if the sample storage cannot be opened?
            }
        }
        // Disconnect notification
        else if (change == StateChange::kInvalid)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_DEBUG() << "Received disconnect notification from RPC Client " ;
            // clang-format on
            cmdOnDisconnect_(endpoint.idx(client));
        }
    }

    /** @brief set stride size and no. of slots.*/
    void setSampleConfiguration(size_t stride, size_t sampleSlots)
    {
        stride_      = stride;
        sampleSlots_ = sampleSlots;
    }

protected:
    /** @brief Stride size of the debitor.*/
    size_t stride_{};
    /** @brief The number of slots. */
    size_t sampleSlots_{PIPC_MAX_CONCURRENT_CLIENT_REQUESTS};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERPTMPLAYER_HPP
