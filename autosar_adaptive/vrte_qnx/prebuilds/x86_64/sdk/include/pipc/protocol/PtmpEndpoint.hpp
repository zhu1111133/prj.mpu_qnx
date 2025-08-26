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

#ifndef PIPC_PROTOCOL_PTMPENDPOINT_HPP
#define PIPC_PROTOCOL_PTMPENDPOINT_HPP

#include "EndpointBase.hpp"
#include "EndpointEntry.hpp"
#include "EndpointId.hpp"
#include "PtpEndpoint.hpp"

#include <array>
#include <atomic>
#include <cstddef>

namespace pipc
{
namespace protocol
{
/**
 * @brief A "Point-to-Multi-Point" endpoint with (de-)multiplexing capabilities.
 *
 * The PtmpEndpoint is used only for incoming messages and cannot send by itself.
 * It additionally contains up to NEndpoints separate PtpEndpoints, which can be used
 * for sending back messages.
 * One of the PtmpLayers takes responsibility of demultiplexing the incoming message to one of the PtpEndpoints and
 * forwarding the message together with the resolved endpoint idx into endpoints.
 * The PtpEndpoints' layers can contain endpoint-specific state information for each layer, while the PtmpLayers
 * typically take care of control flow and can include optional state information related to all PtpEndpoints.
 *
 * @remark
 * Typical use-case examples for a server endpoint:
 *
 * - Each client uses a unique socket to communicate with the server.
 *   This requires demultiplexing on the Network Layer.
 * - Each client uses a dedicated port to identify itself at the server.
 *   This requires demultiplexing on the Transport Layer.
 * - The server establishes a session for each connected client;
 *   sockets & ports can be used multiple times, but the tuple socket|port must be unique.
 *   This requires demultiplexing on the Session Layer.
 *
 * The last use-case is the one we typically use for PIPC components.
 */
template<size_t NEndpoints,
         typename TNetworkLayer,
         typename TTransportLayer,
         typename TSessionLayer,
         typename TAppLayer,
         typename TNetworkPtmpLayer,
         typename TTransportPtmpLayer,
         typename TSessionPtmpLayer,
         typename TAppPtmpLayer>
class PtmpEndpoint : public EndpointBase<TNetworkPtmpLayer, TTransportPtmpLayer, TSessionPtmpLayer, TAppPtmpLayer>
{
    static_assert(!std::is_void<TNetworkLayer>::value, "TNetworkLayer is not allowed to be void.");
    static_assert(!std::is_void<TTransportLayer>::value, "TTransportLayer is not allowed to be void.");
    static_assert(!std::is_void<TSessionLayer>::value, "TSessionLayer is not allowed to be void.");
    static_assert(!std::is_void<TAppLayer>::value, "TAppLayer is not allowed to be void.");

    using BaseClass = EndpointBase<TNetworkPtmpLayer, TTransportPtmpLayer, TSessionPtmpLayer, TAppPtmpLayer>;

public:
    using PtpEndpoint      = protocol::PtpEndpoint<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>;
    using PtpEndpointEntry = EndpointEntry<PtpEndpoint>;

    /**
     * @brief Get the endpoint identified by the given index.
     *
     * If idx refers to an invalid entry, a nullptr is returned.
     */
    PtpEndpoint* get(EndpointId idx)
    {
        PtpEndpoint* endpoint = nullptr;
        if ((idx < NEndpoints) && (endpointEntries_[static_cast<std::size_t>(idx)].isValid()))
        {
            endpoint = &endpointEntries_[static_cast<std::size_t>(idx)].getEndpoint();
        }
        return endpoint;
    }

    /**
     * @brief Get all endpoints including their valid flags.
     *
     * Can be used for a caller to iterate through the endpoints.
     * It is the responsibility of the caller to check whether
     * the endpoints are actually valid.
     *
     * @todo
     * This API exposes too much, we should implement Iterators like
     * with linked lists. Those could automatically skip invalid entries.
     */
    std::array<PtpEndpointEntry, NEndpoints>& getEndpointEntries()
    {
        return endpointEntries_;
    }

    /**
     * @brief Get the number of currently valid endpoints.
     *
     * @remark
     * Used mainly for testing.
     *
     * @todo
     * Do we need this anymore? If not, remove it.
     */
    size_t getValidEndpoints()
    {
        size_t validEndpoints = 0UL;
        for (auto& entry : this->getEndpointEntries())
        {
            if (entry.valid_)
            {
                validEndpoints++;
            }
        }
        return validEndpoints;
    }

    /**
     * @brief Return the index of a given endpoint.
     *
     * @remark
     * If endpoint does not relate to an entry of the called instance, the
     * behavior is undefined.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Address of endpoint is used to calculate result", true) */
    // clang-format on
    EndpointId idx(const PtpEndpoint& endpoint)
    {
        // clang-format off
        /* RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "An addresses are reinterpreted into the type size_t, which results in no page defects.", true) */
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "An addresses are reinterpreted into the type size_t, which results in no page defects.", true) */
        // clang-format on
        size_t diff{reinterpret_cast<size_t>(&endpoint) - reinterpret_cast<size_t>(&endpointEntries_)};
        EndpointId idx{0U};
        if ((std::numeric_limits<EndpointId>::max() * sizeof(PtpEndpointEntry)) >= diff)
        {
            idx = static_cast<EndpointId>(diff / sizeof(PtpEndpointEntry));
        }
        return idx;
    }

    /**
     * @brief Allocate a new endpoint.
     *
     * Returns a pointer to the new endpoint and the idx, if allocation succeeds.
     * If it fails due to no more slots being available, returns a nullptr.
     *
     * @todo
     * Returns the default-constructed endpoint from the array, would be cool to construct it upon allocation.
     */
    PtpEndpoint* allocate(EndpointId& idx)
    {
        for (size_t i = 0UL; i < NEndpoints; i++)
        {
            auto& entry = endpointEntries_[i];
            if (entry.tryAllocate())
            {
                idx = static_cast<EndpointId>(i);
                return &(entry.getEndpoint());
            }
        }
        return nullptr;
    }

    /**
     * @brief Invalidate an endpoint via its endpoint id.
     *
     * Helper function to invalidate endpoints by ids, triggered from protocol layers.
     */
    void invalidate(EndpointId idx)
    {
        endpointEntries_[static_cast<std::size_t>(idx)].invalidate();
    }

    /**
     * @brief Find function to check for an endpoint's existence.
     *
     * The function provides an API to check whether some endpoint is already
     * present in the list of endpoint entries. The endpoint is compared for
     * equality up to NLayer.
     *
     * If a match is found, index is set to the position of the match and a pointer to the endpoint is returned.
     * If no match is found, a nullptr is returned.
     *
     * @remark
     * If multiple matches are possible, only the first match will be returned.
     */
    template<size_t NLayer>
    inline PtpEndpoint* find(PtpEndpoint& endpoint, EndpointId& idx) noexcept
    {
        for (idx = 0U; idx < NEndpoints; idx++)
        {
            PtpEndpointEntry& endpointEntry = endpointEntries_[static_cast<std::size_t>(idx)];
            if ((endpointEntry.isValid()) && (endpoint.template isSame<NLayer>(endpointEntry.getEndpoint())))
            {
                return &endpointEntry.getEndpoint();
            }
        }
        return nullptr;
    }

    /**
     * @brief Receive a message and optional arguments through the endpoint.
     *
     * @todo
     * Proper support of const for msg.
     */
    template<typename TMsg, typename... TArgs>
    inline ReturnCode receive(TMsg& msg, TArgs&&... args)
    {
        auto& nextLayer = this->getNetworkLayer();
        using PayloadRx = typename std::decay<decltype(nextLayer)>::type::PayloadRx;
        using TNewMsg   = typename BaseClass::template Message<PayloadRx, static_cast<size_t>(LayerType::kNetwork)>;
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        If the "msg" object is of type "PtmpEndpoint::Message<...>", a reinterpretation as "TNewMsg*" can be performed.
        The use is the responsibility of the caller.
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
     * Needed for testing, check if we can always use rvalue refs.
     */
    template<typename TMsg, typename... TArgs>
    inline ReturnCode receive(TMsg&& msg, TArgs&&... args)
    {
        auto& nextLayer = this->getNetworkLayer();
        using PayloadRx = typename std::decay<decltype(nextLayer)>::type::PayloadRx;
        using TNewMsg   = typename BaseClass::template Message<PayloadRx, static_cast<size_t>(LayerType::kNetwork)>;
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        If the message template type 'TMsg' uses the 'using Message' type from this class, an interpretation
        as 'TNewMsg*' is not a problem. In other words, if the method 'receive()' is passed any variable of
        type 'PtmpEndpoint::Message<...>'.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A message type is converted into a related message type. See rationale.", true) */
        // clang-format on
        auto& pdu       = *reinterpret_cast<TNewMsg*>(&msg);
        return nextLayer.template receive<static_cast<size_t>(LayerType::kNetwork)>(*this,
                                                                                    pdu,
                                                                                    std::forward<TArgs>(args)...);
    }

private:
    /** @brief A list of all PtpEndpoints. */
    std::array<PtpEndpointEntry, NEndpoints> endpointEntries_{};
};

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_PTMPENDPOINT_HPP
