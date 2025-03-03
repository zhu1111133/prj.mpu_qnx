/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RTE_MOCK_PROVIDER_ENDPOINT_HPP
#define PIPC_RTE_MOCK_PROVIDER_ENDPOINT_HPP

#include "mockins/pipc/network/Socket.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "mocks/pipc/protocol/Mock_PtmpEndpoint.hpp"

namespace pipc
{
using namespace protocol::mock;
namespace rte
{
namespace mock
{
template<size_t NUsers,
         typename TAppLayer     = protocol::mock::Mock_DefaultLayer,
         typename TAppPtmpLayer = protocol::mock::Mock_DefaultLayer>

class Mock_ProviderEndpoint : public protocol::mock::Mock_PtmpEndpoint<NUsers,
                                                                       protocol::mock::Mock_DefaultLayer,
                                                                       protocol::mock::Mock_DefaultLayer,
                                                                       protocol::mock::Mock_DefaultLayer,
                                                                       TAppLayer,
                                                                       protocol::mock::Mock_DefaultLayer,
                                                                       protocol::mock::Mock_DefaultLayer,
                                                                       protocol::mock::Mock_DefaultLayer,
                                                                       TAppPtmpLayer>
{
public:
    MOCK_METHOD1(disconnect, void(const network::Socket&));
    ///* @brief mock getLayer to return mocked DefaultLayer*///
    template<size_t>
    Mock_DefaultLayer& getLayer()
    {
        return getLayer_();
    }
    template<size_t>
    const Mock_DefaultLayer& getLayer() const
    {
        return getLayerC_();
    }
    MOCK_METHOD0_T(getLayer_, Mock_DefaultLayer&());
    MOCK_CONST_METHOD0_T(getLayerC_, const Mock_DefaultLayer&());
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_MOCK_PROVIDER_ENDPOINT_HPP
