/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
    /** @brief An embedded mocked layer, which can be returned via getLayer. */
    Mock_DefaultLayer layer;
};

} // namespace mock
} // namespace protocol
} // namespace pipc

#endif // PROTOCOL_MOCK_ENDPOINT_BASE_HPP
