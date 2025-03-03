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
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_INFO() << "Disconnecting socket: " << socket.getName() ;
        // clang-format on
        for (auto& entry : this->getEndpointEntries())
        {
            if (entry.isValid() && (entry.getEndpoint().getNetworkLayer().getSocket() == &socket))
            {
                // Inform the upper layer first, after that it is safe to invalidate
                // TODO: Implement proper onNotification function in the session layer
                protocol::ForwardNotification<static_cast<size_t>(protocol::LayerType::kSession)>(*this,
                                                                                                  StateChange::kInvalid,
                                                                                                  entry.getEndpoint());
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
                protocol::ForwardNotification<static_cast<size_t>(protocol::LayerType::kSession)>(*this,
                                                                                                  StateChange::kInvalid,
                                                                                                  entry.getEndpoint());
                entry.invalidate();
            }
        }
    }
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_PROVIDERENDPOINT_HPP
