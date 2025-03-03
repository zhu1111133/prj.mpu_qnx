/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RTE_PROVIDERENDPOINT_HPP
#define PIPC_RTE_PROVIDERENDPOINT_HPP

#include "pipc/network/PtmpLayer.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/PtmpEndpoint.hpp"
#include "pipc/session/ProviderPtmpLayer.hpp"
#include "pipc/session/ProviderPtpLayer.hpp"
#include "pipc/transport/PtmpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

namespace pipc
{
namespace rte
{
template<size_t NUsers, typename TAppLayer = protocol::DefaultLayer, typename TAppPtmpLayer = protocol::DefaultLayer>
class ProviderEndpoint : public protocol::PtmpEndpoint<NUsers,
                                                       network::PtpLayer,
                                                       transport::PtpLayer,
                                                       session::ProviderPtpLayer,
                                                       TAppLayer,
                                                       network::PtmpLayer,
                                                       transport::PtmpLayer,
                                                       session::ProviderPtmpLayer,
                                                       TAppPtmpLayer>
{
    using BaseClass = protocol::PtmpEndpoint<NUsers,
                                             network::PtpLayer,
                                             transport::PtpLayer,
                                             session::ProviderPtpLayer,
                                             TAppLayer,
                                             network::PtmpLayer,
                                             transport::PtmpLayer,
                                             session::ProviderPtmpLayer,
                                             TAppPtmpLayer>;
    /** @brief StateChange shortcut. */
    using StateChange = protocol::LayerStateChange;

public:
    using BaseClass::BaseClass;
    using Socket = network::Socket;

    /**
     * @brief Disconnect all Users related to a socket from the list.
     */
    void disconnect(const Socket& socket)
    {
        PIPC_LOG_INFO() << "Disconnecting socket: " << socket.getName() << std::endl;
        for (auto& entry : this->getEndpointEntries())
        {
            if (entry.isValid() && (entry.getEndpoint().getSocket() == &socket))
            {
                // Inform the upper layer first, after that it is safe to invalidate
                // TODO: Implement proper onNotification function in the session layer
                protocol::ForwardNotification<protocol::kSession>(*this, StateChange::kInvalid, entry.getEndpoint());
                entry.invalidate();
            }
        }
    }

    /**
     * @brief Disconnect all Users from the list.
     */
    void disconnect()
    {
        for (auto& entry : this->getEndpointEntries())
        {
            if (entry.isValid())
            {
                // Inform the upper layer first, after that it is safe to invalidate
                // TODO: Implement proper onNotification function in the session layer
                protocol::ForwardNotification<protocol::kSession>(*this, StateChange::kInvalid, entry.getEndpoint());
                entry.invalidate();
            }
        }
    }
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_PROVIDERENDPOINT_HPP
