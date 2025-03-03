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

#ifndef PIPC_RTE_USERENDPOINT_HPP
#define PIPC_RTE_USERENDPOINT_HPP

#include "pipc/network/PtpLayer.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/Message.hpp"
#include "pipc/protocol/Protocol.hpp"
#include "pipc/protocol/PtpEndpoint.hpp"
#include "pipc/session/UserPtpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

namespace pipc
{
namespace rte
{
/**
 * @brief An endpoint definition for a session user.
 *
 * This endpoint specializes a generic endpoint to fit to the requirements of a
 * session user. All layers except the app layer are pre-configured,
 * also this endpoint provides APIs for managing the user's connection.
 */

template<typename TAppLayer = protocol::DefaultLayer>
class UserEndpoint
    : public protocol::PtpEndpoint<network::PtpLayer, transport::PtpLayer, session::UserPtpLayer, TAppLayer>
{
    using BaseClass  = protocol::PtpEndpoint<network::PtpLayer, transport::PtpLayer, session::UserPtpLayer, TAppLayer>;
    using LayerType  = protocol::LayerType;
    using LayerState = protocol::LayerState;
    using LayerStateChange = protocol::LayerStateChange;

public:
    using BaseClass::BaseClass;
    using NetworkLayer   = network::PtpLayer;
    using TransportLayer = transport::PtpLayer;
    using SessionLayer   = session::UserPtpLayer;
    using AppLayer       = TAppLayer;

    /**
     * @brief Function to set the provider info.
     */
    void init(network::Socket& socket, transport::Port port)
    {
        this->getNetworkLayer().init(socket);
        this->getTransportLayer().setDstPort(port);
    }

    /**
     * @brief Deinitialization.
     *
     * Calls the deinit callback of the session layer,
     * which automatically sends a disconnect notification if a session is currently active.
     */
    void deinit()
    {
        this->getSessionLayer().template deinit<static_cast<size_t>(LayerType::kSession)>(*this);
    }

    /** @brief Try to connect to the provider. */
    ReturnCode requestConnection()
    {
        return this->getSessionLayer().template requestActivation<static_cast<size_t>(LayerType::kSession)>(*this);
    }

    /** @brief Get the current connection state. */
    LayerState getConnectionState()
    {
        return this->getSessionLayer().template getState();
    }
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_USERENDPOINT_HPP
