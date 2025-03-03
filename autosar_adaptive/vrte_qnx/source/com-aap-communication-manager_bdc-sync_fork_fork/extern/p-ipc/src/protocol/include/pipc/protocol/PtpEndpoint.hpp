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

#ifndef PIPC_PROTOCOL_PTPENDPOINT_HPP
#define PIPC_PROTOCOL_PTPENDPOINT_HPP

#include "EndpointBase.hpp"

namespace pipc
{
namespace protocol
{
/**
 * @brief A specialization for a Point-to-Point Endpoint.
 *
 * A PTP Endpoint is used for (logical) Point-To-Point connections.
 * It can be used for sending and/or receiving messages.
 *
 * @param TNetworkLayer   The implementation for the network layer.
 * @param TTransportLayer The implementation for the transport layer.
 * @param TSessionLayer   The implementation for the session layer.
 * @param TAppLayer       The implementation for the app layer.
 */
template<typename TNetworkLayer, typename TTransportLayer, typename TSessionLayer, typename TAppLayer>
class PtpEndpoint : public EndpointBase<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>
{
    using BaseClass  = EndpointBase<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>;

public:

    /** @brief Default constructor. */
    constexpr PtpEndpoint() = default;

    /**
     * @brief Receive a message and optional arguments through the endpoint.
     *
     * @todo
     * Proper support of const for msg.
     */
    template<typename TMsg, typename... TArgs>
    inline ReturnCode receive(TMsg& msg, TArgs&&... args)
    {
        auto& nextLayer = this->template getLayer<static_cast<size_t>(LayerType::kNetwork)>();
        using PayloadRx = typename std::decay<decltype(nextLayer)>::type::PayloadRx;
        using TNewMsg   = typename BaseClass::template Message<PayloadRx, static_cast<size_t>(LayerType::kNetwork)>;
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        As long as the message type 'TMsg' is art-related to the message type 'TNewMsg' created here, nothing should
        stand in the way of a reinterpret cast. At the point where the 'using message' from this class should also be
        used to create the message that is handed over to the receive method, the art cue means.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A message type is converted into a related message type. See rationale.", true) */
        // clang-format on
        auto& pdu       = *reinterpret_cast<TNewMsg*>(&msg);
        return nextLayer.template receive<static_cast<size_t>(LayerType::kNetwork)>(*this,
                                                                                    pdu,
                                                                                    std::forward<TArgs>(args)...);
    }

    /**
     * @brief Receive a message and optional arguments through the endpoint.
     *
     * @todo
     * This variant is used for testing, find out if we can use an rvalue ref without any
     * problems as default case.
     */
    template<typename TMsg, typename... TArgs>
    inline ReturnCode receive(TMsg&& msg, TArgs&&... args)
    {
        auto& nextLayer = this->template getLayer<static_cast<size_t>(LayerType::kNetwork)>();
        using PayloadRx = typename std::decay<decltype(nextLayer)>::type::PayloadRx;
        using TNewMsg   = typename BaseClass::template Message<PayloadRx, static_cast<size_t>(LayerType::kNetwork)>;
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        As long as the message type 'TMsg' is art-related to the message type 'TNewMsg' created here, nothing should
        stand in the way of a reinterpret cast. At the point where the 'using message' from this class should also be
        used to create the message that is handed over to the receive method, the art cue means.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A message type is converted into a related message type. See rationale.", true) */
        // clang-format on
        auto& pdu       = *reinterpret_cast<TNewMsg*>(&msg);
        return nextLayer.template receive<static_cast<size_t>(LayerType::kNetwork)>(*this,
                                                                                    pdu,
                                                                                    std::forward<TArgs>(args)...);
    }
};

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_PTPENDPOINT_HPP
