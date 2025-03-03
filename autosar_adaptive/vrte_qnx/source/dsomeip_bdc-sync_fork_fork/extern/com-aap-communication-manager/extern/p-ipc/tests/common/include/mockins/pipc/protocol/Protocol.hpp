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

#ifndef PIPC_PROTOCOL_PROTOCOL_HPP
#define PIPC_PROTOCOL_PROTOCOL_HPP

#include "PtmpEndpoint.hpp"
#include "PtpEndpoint.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/Message.hpp"

#include <stddef.h>
#include <stdint.h>
#include <utility>

// TODO: We need to set up mock this properly to enable EXPECT_CALLs.

namespace pipc
{
namespace protocol
{
/**
 * @brief Create a new message for the given PtpEndpoint and layer.
 */
template<typename TPayload, size_t NLayer, typename T0, typename T1, typename T2, typename T3>
constexpr Message<TPayload, NLayer, T0, T1, T2, T3> CreateMessage(PtpEndpoint<T0, T1, T2, T3>&)
{
    using TMsg = typename PtpEndpoint<T0, T1, T2, T3>::template Message<TPayload, NLayer>;
    return TMsg{};
}

/**
 * @brief Forward a received message and optional arguments to the next upper layer.
 *
 * API for PtpEndpoints, which can be called by the layers.
 */
template<size_t NLayer, typename TMsg, typename T0, typename T1, typename T2, typename T3, typename... TArgs>
constexpr typename std::enable_if<(NLayer < static_cast<size_t>(LayerType::kApp)), ReturnCode>::type Forward(
    PtpEndpoint<T0, T1, T2, T3>&,
    TMsg&,
    TArgs&&...)
{
}

/**
 * @brief Forward a received message and optional arguments to the next upper layer.
 *
 * API for PtmpEndpoints, which can be called by the layers.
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
constexpr typename std::enable_if<(NLayer < static_cast<size_t>(LayerType::kApp)), ReturnCode>::type Forward(
    PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>&,
    TMsg&,
    TArgs&&...)
{
    return ReturnCode::kOk;
}

/** @brief Sink for no additional layers to receive from. */
template<size_t NLayer, typename TEndpoint, typename TMsg, typename... TArgs>
constexpr typename std::enable_if<(NLayer == static_cast<size_t>(LayerType::kApp)), ReturnCode>::type Forward(TEndpoint&,
                                                                                                              TMsg&,
                                                                                                              TArgs&&...)
{
    return ReturnCode::kOk;
}

/**
 * @brief Forward a state change notification and optional arguments to the next upper layer.
 *
 * API for PtpEndpoints, which can be called by the layers.
 */
template<size_t NLayer, typename T0, typename T1, typename T2, typename T3, typename... TArgs>
constexpr typename std::enable_if<(NLayer < static_cast<size_t>(LayerType::kApp)), void>::type ForwardNotification(
    PtpEndpoint<T0, T1, T2, T3>&,
    LayerStateChange,
    TArgs&&...)
{
}

/**
 * @brief Forward a state change notification and optional arguments to the next upper layer.
 *
 * API for PtmpEndpoints, which can be called by the layers.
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
         typename T7,
         typename... TArgs>
constexpr typename std::enable_if<(NLayer < static_cast<size_t>(LayerType::kApp)), void>::type ForwardNotification(
    PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>&,
    LayerStateChange,
    TArgs&&...)
{
}

/** @brief Sink for no additional layers to forward notifications to. */
template<size_t NLayer, typename TEndpoint, typename... TArgs>
constexpr typename std::enable_if<(NLayer == static_cast<size_t>(LayerType::kApp)), void>::type ForwardNotification(
    TEndpoint&,
    LayerStateChange,
    TArgs&&...)
{
}

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_PROTOCOL_HPP
