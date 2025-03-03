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

#ifndef PIPC_PROTOCOL_TESTING_MOCK_DEFAULT_LAYER_HPP
#define PIPC_PROTOCOL_TESTING_MOCK_DEFAULT_LAYER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/session/SessionId.hpp"
#include "pipc/transport/Port.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace protocol
{
namespace mock
{
/** @brief Mock of a protocol's DefaultLayer. */
class Mock_DefaultLayer
{
public:
    using Header      = utils::Placeholder;
    using PayloadRx   = utils::Placeholder;
    using StateChange = LayerStateChange;
    using State       = LayerState;

    /** @brief Mock of prepare method */
    MOCK_METHOD1(prepare, void(Header&));

    /** @brief Mock of a send method, with optional check of the msg address. */
    template<typename T>
    constexpr ReturnCode send(const T& msg)
    {
        return send_(&msg);
    }
    MOCK_METHOD1(send_, ReturnCode(const void*));

    /** @brief Mock of a onNotification method, where the forwarded StateChange can be optionally checked. */
    template<size_t NLayer, typename E, typename... TArgs>
    constexpr void onNotification(E&, StateChange state, TArgs&&...)
    {
        onNotification_(state);
    }
    MOCK_METHOD1(onNotification_, void(StateChange));

    /** @brief Mock of a receive function, with optional check of the msg address. */
    template<size_t NLayer, typename TMsg, typename TEndpoint, typename... TArgs>
    constexpr ReturnCode receive(TEndpoint&, TMsg& msg, TArgs&&...)
    {
        return receive_(&msg);
    }
    MOCK_METHOD1(receive_, ReturnCode(const void*));

    /** @brief Mock of an activation request. */
    template<size_t NLayer, typename TEndpoint, typename... TArgs>
    constexpr ReturnCode requestActivation(TEndpoint&, TArgs&&...)
    {
        return requestActivation_();
    }
    MOCK_METHOD0(requestActivation_, ReturnCode());

    /** @brief Mock of an deactivation request. */
    template<size_t NLayer, typename TEndpoint, typename... TArgs>
    constexpr ReturnCode requestDeactivation(TEndpoint&, TArgs&&...)
    {
        return requestDeactivation_();
    }
    MOCK_METHOD0(requestDeactivation_, ReturnCode());

    /** @brief Mock of getState method */
    MOCK_METHOD0(getState, State());
    MOCK_CONST_METHOD0(getSrcPort, transport::Port());
    MOCK_METHOD1(setSrcPort, void(transport::Port));
    MOCK_METHOD0(getProviderId, const session::ProviderId&());

    /** @brief Mock of init method (actually from ProviderPtpLayer). */
    MOCK_METHOD1(init, void(session::SessionId));
    MOCK_METHOD1(init, void(session::ProviderId));

    /** @brief Mock of getSessionId method (actually from UserPtpLayer). */
    MOCK_METHOD0(getSessionId, session::SessionId());
};

} // namespace mock
} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_TESTING_MOCK_DEFAULT_LAYER_HPP
