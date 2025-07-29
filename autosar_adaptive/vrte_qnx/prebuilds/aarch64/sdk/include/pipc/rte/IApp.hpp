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

#ifndef PIPC_RTE_IAPP_HPP
#define PIPC_RTE_IAPP_HPP

#include "pipc/network/Socket.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

namespace pipc
{
namespace rte
{
/**
 * @brief Interface for a PIPC app.
 *
 * This interface provides an API to control service providers & users from outside,
 * for example via a runtime. This way the runtime can forward availability information
 * about providers and sockets.
 */
class IApp
{
public:
    using ProviderId = session::ProviderId;
    using Socket     = network::Socket;
    using Port       = transport::Port;
    using LayerState = protocol::LayerState;

    /** @brief Get the ProviderId associated with the app. */
    virtual const ProviderId& getProviderId() = 0;

    /** @brief Get the port. */
    virtual Port getPort() const = 0;

    /** @brief Get the segment size. */
    virtual size_t getSegmentSize() const = 0;

    /** @brief Check if the App is a Provider or a User. */
    virtual bool isProvider() = 0;

    /** @brief Initialize an app. */
    virtual void init(bool standalone = false) = 0;

    /** @brief Inform the app that a Provider has become available. */
    virtual void onProviderOnline(Socket& socket, Port port) = 0;

    /** @brief Inform the app that a Provider has become unavailable. */
    virtual void onProviderOffline() = 0;

    /** @brief Inform the app that a socket has become unavailable. */
    virtual void onSocketOffline(Socket& socket) = 0;

    /** @brief Get grant flag. This method should be used by the com-layer. */
    virtual bool isGrantDenied() const = 0;

    /** @brief Set that the grant has been denied. */
    virtual void setGrantDenied() = 0;
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_IAPP_HPP
