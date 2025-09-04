/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
        this->template getLayer<protocol::kNetwork>().init(socket);
        this->template getLayer<protocol::kTransport>().setDstPort(port);
    }

    /**
     * @brief Deinitialization.
     *
     * Calls the deinit callback of the session layer,
     * which automatically sends a disconnect notification if a session is currently active.
     */
    void deinit()
    {
        this->template getLayer<LayerType::kSession>().template deinit<LayerType::kSession>(*this);
    }

    /** @brief Try to connect to the provider. */
    ReturnCode requestConnection()
    {
        return this->template getLayer<LayerType::kSession>().template requestActivation<LayerType::kSession>(*this);
    }

    /** @brief Get the current connection state. */
    LayerState getConnectionState()
    {
        return this->template getLayer<LayerType::kSession>().template getState();
    }
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_USERENDPOINT_HPP
