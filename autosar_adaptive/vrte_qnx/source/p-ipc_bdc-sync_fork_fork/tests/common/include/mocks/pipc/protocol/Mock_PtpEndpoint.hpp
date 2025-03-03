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

#ifndef PIPC_PROTOCOL_TESTING_MOCK_PTP_ENDPOINT_HPP
#define PIPC_PROTOCOL_TESTING_MOCK_PTP_ENDPOINT_HPP

#include "Mock_DefaultLayer.hpp"
#include "Mock_EndpointBase.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "pipc/protocol/Message.hpp"

using Port = uint16_t;

namespace pipc
{
namespace protocol
{
namespace mock
{
/** @brief Mock of a PtpEndpoint with one layer for testing. */
template<typename TNetworkLayer, typename TTransportLayer, typename TSessionLayer, typename TAppLayer>
class Mock_PtpEndpoint : public Mock_EndpointBase<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>
{
public:
    template<typename T, size_t NLayer = static_cast<size_t>(LayerType::kApp)>
    using Message = Message<T, NLayer, TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>;

    Mock_PtpEndpoint& operator=(const Mock_PtpEndpoint&)
    {
        return *this;
    }

    /** @brief Mock of a send method, with optional check of the msg address. */
    template<typename T>
    constexpr ReturnCode send(const T& msg)
    {
        return send_(&msg);
    }
    MOCK_METHOD1(send_, ReturnCode(const void*));

    MOCK_CONST_METHOD0(getSocket, network::Socket*());
    /** @brief Mock of a sendDatagram method, with optional check of the msg address. */
    template<typename T>
    constexpr ReturnCode sendDatagram(const T& msg)
    {
        return sendDatagram_(&msg);
    }
    MOCK_METHOD1(sendDatagram_, ReturnCode(const void*));

    /** @brief Mock of a receive method. */
    template<typename TMsg, typename... TArgs>
    constexpr ReturnCode receive(TMsg&& msg, TArgs&&...)
    {
        return receive_(&msg);
    }
    MOCK_METHOD1(receive_, ReturnCode(const void*));

    void init(network::Socket& socket, Port dstPort, Port srcPort = 0)
    {
        (void)socket;
        (void)dstPort;
        (void)srcPort;
    }
};

} // namespace mock
} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_TESTING_MOCK_PTP_ENDPOINT_HPP
