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

#ifndef PIPC_PROTOCOL_DEFAULTLAYER_HPP
#define PIPC_PROTOCOL_DEFAULTLAYER_HPP

#include "Layer.hpp"
#include "Message.hpp"
#include "Protocol.hpp"

namespace pipc
{
namespace protocol
{
/**
 * @brief A Layer definition with some default functionality.
 *
 * This default layer serves as a skeleton to provide an
 * interface and basic passthrough behavior.
 *
 * @todo
 * We still need to implement requestActivation and requestDeactivation.
 */
class DefaultLayer
{
public:
    /** @brief State shortcut. */
    using State = LayerState;

    /** @brief StateChange shortcut. */
    using StateChange = LayerStateChange;

    /** @brief PtpEndpoint shortcut for derived classes. */
    template<typename... Types>
    using PtpEndpoint = protocol::PtpEndpoint<Types...>;

    /** @brief Message shortcut for derived classes. */
    template<typename TPayload, size_t NLayer, typename... Types>
    using Message = protocol::Message<TPayload, NLayer, Types...>;

    /** @brief The header information for messages of this layer. */
    using Header = Placeholder;

    /** @brief The payload for incoming messages of this layer. */
    using PayloadRx = Placeholder;

    /** @brief The payload for outgoing messages of this layer. */
    using PayloadTx = Placeholder;

    /** @brief Equal operator. */
    inline bool operator==(DefaultLayer) const
    {
        return true;
    }

    /**
     * @brief The interface to fill the header for outgoing messages.
     *
     * @remark
     * The default layer does not contribute any header information.
     */
    // clang-format off
    // coverity[autosar_cpp14_m0_1_8_violation] This function is required because it is called in a common function with other object functions.
    static constexpr void prepare(Header&)
    // clang-format on
    {
    }

    /**
     * @brief Get the state of this layer.
     *
     * @remark
     * The default layer returns the lower layer's state.
     */
    template<size_t N, typename E>
    static constexpr LayerState getState(E& endpoint)
    {
        return endpoint.template getLayer<N - 1UL>().getState();
    }

    /**
     * @brief Process a state change from a lower layer.
     *
     * @remark
     * The default layer passes the state change to the next layer.
     */
    template<size_t NLayer, typename E, typename... TArgs>
    static constexpr void onNotification(E& endpoint, StateChange state, TArgs&&... args)
    {
        protocol::ForwardNotification<NLayer>(endpoint, state, std::forward<TArgs>(args)...);
    }

    /**
     * @brief Receive a message and optional additional arguments.
     *
     * Variant for PtpEndpoints. Note that
     * TMsg is actually a protocol::Message configured for this header,
     * so header() and payload() can be directly called.
     *
     * @remark
     * The default layer simply passes the message to the next layer.
     *
     * A real layer can override this and should then do the following:
     * - Check if the message is really addressed at this layer
     * -> If no, validate and forward it
     * -> If yes, process it and forward state changes, if necessary
     */
    template<size_t NLayer, typename TMsg, typename T0, typename T1, typename T2, typename T3, typename... TArgs>
    static constexpr ReturnCode receive(PtpEndpoint<T0, T1, T2, T3>& endpoint, TMsg& msg, TArgs&&... args)
    {
        return protocol::Forward<NLayer>(endpoint, msg, std::forward<TArgs>(args)...);
    }

    /**
     * @brief Receive a message and optional additional arguments.
     *
     * Variant for PtmpEndpoints.
     */
    template<size_t NLayer,
             typename TMsg,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7,
             typename... TArgs>
    static constexpr ReturnCode receive(PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                                        TMsg& msg,
                                        TArgs&&... args)
    {
        return protocol::Forward<NLayer>(endpoint, msg, std::forward<TArgs>(args)...);
    }
};

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_DEFAULTLAYER_HPP
