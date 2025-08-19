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

#ifndef PROTOCOL_MOCK_ENDPOINT_BASE_HPP
#define PROTOCOL_MOCK_ENDPOINT_BASE_HPP

#include "Mock_DefaultLayer.hpp"
#include "pipc/ReturnCode.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace protocol
{
namespace mock
{
template<typename TNetworkLayer, typename TTransportLayer, typename TSessionLayer, typename TAppLayer>
class Mock_EndpointBase
{
public:
    template<typename T>
    ReturnCode sendDatagram(const T&)
    {
        return sendDatagram_();
    }
    MOCK_METHOD0(sendDatagram_, ReturnCode());

    ///* @brief mock getLayer to return mocked DefaultLayer*///
    template<size_t>
    const Mock_DefaultLayer& getLayer() const
    {
        return layer;
    }
    template<size_t>
    Mock_DefaultLayer& getLayer()
    {
        return layer;
    }

    /** @brief Shortcut to get the network layer. */
    constexpr TNetworkLayer& getNetworkLayer()
    {
        return networkLayer;
    }

    /** @brief Shortcut to get the network layer. */
    constexpr const TNetworkLayer& getNetworkLayer() const
    {
        return networkLayer;
    }

    /** @brief Shortcut to get the transport layer. */
    constexpr TTransportLayer& getTransportLayer()
    {
        return transportLayer;
    }

    /** @brief Shortcut to get the transport layer. */
    constexpr const TTransportLayer& getTransportLayer() const
    {
        return transportLayer;
    }

    /** @brief Shortcut to get the session layer. */
    constexpr TSessionLayer& getSessionLayer()
    {
        return sessionLayer;
    }

    /** @brief Shortcut to get the session layer. */
    constexpr const TSessionLayer& getSessionLayer() const
    {
        return sessionLayer;
    }

    /** @brief Shortcut to get the app layer. */
    constexpr TAppLayer& getAppLayer()
    {
        return layer;
    }

    /** @brief Shortcut to get the app layer. */
    constexpr const TAppLayer& getAppLayer() const
    {
        return layer;
    }


    /** @brief An embedded mocked layer, which can be returned via getLayer. */
    Mock_DefaultLayer layer;

    TNetworkLayer networkLayer;
    TTransportLayer transportLayer;
    TSessionLayer sessionLayer;
};

} // namespace mock
} // namespace protocol
} // namespace pipc

#endif // PROTOCOL_MOCK_ENDPOINT_BASE_HPP
