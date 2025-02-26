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

#ifndef PIPC_PROTOCOL_ENDPOINTBASE_HPP
#define PIPC_PROTOCOL_ENDPOINTBASE_HPP

#include "Message.hpp"
//#include "Protocol.hpp"
#include "Layer.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/utils/Tuple.hpp"

#include <iostream>
#include <tuple>

namespace pipc
{
namespace protocol
{
namespace internal
{
/**
 * @brief Definition of a Datagram with only 2 layers and specific headers.
 *
 * @todo
 * If we define a datagram like this we cannot insert a network header
 * (currently not used anyway, though).
 *
 * @todo
 * Doesn't belong here, clean up when refactoring the protocol component.
 */
template<typename TPayload, typename TNetworkHeader, typename TTransportHeader>
class Datagram
{
public:
    TTransportHeader& header() const
    {
        return data_.template get<static_cast<size_t>(protocol::LayerType::kTransport)>();
    }

    TPayload& payload() const
    {
        return data_.template get<static_cast<int>(protocol::LayerType::kTransport) + 1>();
    }

private:
    alignas(8) utils::Tuple<TNetworkHeader, TTransportHeader, TPayload> data_{};
};

} // namespace internal

/**
 * @brief Base class for an Endpoint with a configurable protocol stack of up to 4 layers.
 *
 * Layers are set from low to high, defining Network, Transport, Session & App.
 * The lowest layer must provide a send function. Layers can be stubbed
 * out by providing a 'DefaultLayer' class as template argument.
 * EndpointBase provides send & receive functions and some
 * helpers.
 *
 * Compared to the OSI's definition of Service Access Points,
 * the Endpoint provides the following methods to layers via the
 * Protocol API:
 * REQ:
 * - For requesting messages to be sent, the layers call the Endpoint's
 *   send function directly
 * - For requesting state changes, the Endpoint is requested explicitly
 *   by an external trigger outside of the layers
 *
 * CONF:
 * - Return codes are handled primarily by the Endpoint
 *
 * IND:
 * - Layers pass on notifications about changes of their state
 *   instead of indications
 *
 * RESP:
 * - Responses to notifications are handled in the layers' implementation
 *
 * @param TNetworkLayer   The implementation for the network layer.
 * @param TTransportLayer The implementation for the transport layer.
 * @param TSessionLayer   The implementation for the session layer.
 * @param TAppLayer       The implementation for the app layer.
 */
template<typename TNetworkLayer, typename TTransportLayer, typename TSessionLayer, typename TAppLayer>
class EndpointBase
{
    static_assert(!std::is_void<TNetworkLayer>::value, "TNetworkLayer is not allowed to be void.");
    static_assert(!std::is_void<TTransportLayer>::value, "TTransportLayer is not allowed to be void.");
    static_assert(!std::is_void<TSessionLayer>::value, "TSessionLayer is not allowed to be void.");
    static_assert(!std::is_void<TAppLayer>::value, "TAppLayer is not allowed to be void.");

protected:
    /**
     * @brief All layers combined in a tuple.
     *
     * @remark
     * Dev Hint:
     * If you see errors like Endpoint cannot be copied because std::tuple of this variable
     * doesn't provide a copy assignment, it is because one of the single layers doesn't provide it.
     * Unfortunately C++ cannot tell which layer it is...
     *
     * @todo
     * utils::Tuple leads to strange warnings. Better use std::tuple
     * for now (or ever), as it is more sophisticated.
     */
    std::tuple<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer> layers_{};

public:
    /** @brief Short form for messages over this endpoint. */
    template<typename T, size_t NLayer = static_cast<size_t>(LayerType::kApp)>
    using Message = Message<T, NLayer, TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>;
    template<typename T, size_t NLayer>
    static constexpr Message<T, NLayer> createMessage()
    {
        return Message<T, NLayer>{};
    }

    /** @brief Shortcut to get the network layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr TNetworkLayer& getNetworkLayer()
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>();
    }

    /** @brief Shortcut to get the network layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr const TNetworkLayer& getNetworkLayer() const
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>();
    }

    /** @brief Shortcut to get the transport layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr TTransportLayer& getTransportLayer()
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>();
    }

    /** @brief Shortcut to get the transport layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr const TTransportLayer& getTransportLayer() const
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>();
    }

    /** @brief Shortcut to get the session layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr TSessionLayer& getSessionLayer()
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kSession)>();
    }

    /** @brief Shortcut to get the session layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr const TSessionLayer& getSessionLayer() const
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kSession)>();
    }

    /** @brief Shortcut to get the app layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr TAppLayer& getAppLayer()
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    }

    /** @brief Shortcut to get the app layer. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "using class members in this function", false); */
    constexpr const TAppLayer& getAppLayer() const
    {
        return getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    }

    /** @brief Check whether this endpoint is identical to another one up to NLayer. */
    /* RULECHECKER_comment(1, 2, check_member_function_missing_static, "using class members in this function", false); */
    template<size_t NLayer>
    bool isSame(const EndpointBase& other) const
    {
        bool same = true;
        same      = (getLayer<static_cast<size_t>(LayerType::kNetwork)>()
                == other.getLayer<static_cast<size_t>(LayerType::kNetwork)>());
        if (NLayer >= static_cast<size_t>(LayerType::kTransport))
        {
            same = same
                   && (getLayer<static_cast<size_t>(LayerType::kTransport)>()
                       == other.getLayer<static_cast<size_t>(LayerType::kTransport)>());
        }
        if (NLayer >= static_cast<size_t>(LayerType::kSession))
        {
            same = same
                   && (getLayer<static_cast<size_t>(LayerType::kSession)>()
                       == other.getLayer<static_cast<size_t>(LayerType::kSession)>());
        }
        if (NLayer >= static_cast<size_t>(LayerType::kApp))
        {
            same = same
                   && (getLayer<static_cast<size_t>(LayerType::kApp)>()
                       == other.getLayer<static_cast<size_t>(LayerType::kApp)>());
        }
        return same;
    }

    /**
     * @brief Send a pre-allocated message.
     */
    /* RULECHECKER_comment(1, 2, check_member_function_missing_static, "using class members in this function", false); */
    template<typename T, size_t NLayer>
    ReturnCode send(Message<T, NLayer>& pdu)
    {
        // PIPC_LOG_DEBUG() << "EndpointBase: Sending pdu..." ;
        // TODO: Which layers do we check before sending?
        getLayer<static_cast<size_t>(LayerType::kNetwork)>().prepare(
            pdu.template getHeader<static_cast<size_t>(LayerType::kNetwork)>());
        if (NLayer > static_cast<size_t>(LayerType::kTransport))
        {
            getLayer<static_cast<size_t>(LayerType::kTransport)>().prepare(
                pdu.template getHeader<static_cast<size_t>(LayerType::kTransport)>());
        }
        if (NLayer > static_cast<size_t>(LayerType::kSession))
        {
            getLayer<static_cast<size_t>(LayerType::kSession)>().prepare(
                pdu.template getHeader<static_cast<size_t>(LayerType::kSession)>());
        }
        // The next condition is not necessary, because the message is already constructed,
        // and the header of the kApp is already a part of the message.
        // if (NLayer > static_cast<size_t>(LayerType::kApp))
        //{
        //    getLayer<static_cast<size_t>(LayerType::kApp)>().prepare(
        //        pdu.template getHeader<static_cast<size_t>(LayerType::kApp)>());
        //}
        return getLayer<static_cast<size_t>(LayerType::kNetwork)>().send(pdu);
    }

    /**
     * @brief Send a SDU message of type T through the endpoint.
     * Messages over this api are sent via the control link
     *
     * @param NLayer : The headers to consider for sending (by default all).
     */
    /* RULECHECKER_comment(1, 2, check_member_function_missing_static, "using class members in this function", false); */
    template<typename T, size_t NLayer = static_cast<size_t>(LayerType::kApp)>
    ReturnCode send(const T& sdu)
    {
        // PIPC_LOG_DEBUG() << "EndpointBase: Sending sdu..." ;
        Message<T, NLayer> pdu;
        // TODO: Which layers do we check before sending?
        getLayer<static_cast<size_t>(LayerType::kNetwork)>().prepare(
            pdu.template getHeader<static_cast<size_t>(LayerType::kNetwork)>());
        if (NLayer >= static_cast<size_t>(LayerType::kTransport))
        {
            getLayer<static_cast<size_t>(LayerType::kTransport)>().prepare(
                pdu.template getHeader<static_cast<size_t>(LayerType::kTransport)>());
        }
        if (NLayer >= static_cast<size_t>(LayerType::kSession))
        {
            getLayer<static_cast<size_t>(LayerType::kSession)>().prepare(
                pdu.template getHeader<static_cast<size_t>(LayerType::kSession)>());
        }
        if (NLayer >= static_cast<size_t>(LayerType::kApp))
        {
            getLayer<static_cast<size_t>(LayerType::kApp)>().prepare(
                pdu.template getHeader<static_cast<size_t>(LayerType::kApp)>());
        }
        pdu.payload() = sdu;
        return getLayer<static_cast<size_t>(LayerType::kNetwork)>().send(pdu);
    }

    /**
     * @brief Send a datagram message of type T through the endpoint.
     *
     * This variant is used to directly reach an endpoint without going through
     * the protocol stack.
     *
     * @todo
     * A datagram is not part of a default protocol stack.
     * Clean this up with the protocol component refactoring.
     */
    /* RULECHECKER_comment(1, 2, check_member_function_missing_static, "using class members in this function", false); */
    template<typename T>
    ReturnCode sendDatagram(const T& msg)
    {
        internal::Datagram<T, typename TNetworkLayer::Header, typename TTransportLayer::DataHeader> pdu;
        getLayer<static_cast<size_t>(LayerType::kTransport)>().prepare(pdu.header());
        pdu.payload() = msg;
        return getLayer<static_cast<size_t>(LayerType::kNetwork)>().send(pdu);
    }

    /** @brief Get a specific layer of the endpoint. */
    template<size_t N>
    inline auto getLayer() -> decltype(std::get<N>(layers_))&
    {
        return std::get<N>(layers_);
    }

    template<size_t N>
    inline auto getLayer() const -> decltype(std::get<N>(layers_))&
    {
        return std::get<N>(layers_);
    }
};

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_ENDPOINTBASE_HPP
