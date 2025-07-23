#ifndef PIPC_RTE_MOCK_IAPP_HPP
#define PIPC_RTE_MOCK_IAPP_HPP

#include "pipc/rte/IApp.hpp"

#include "gmock/gmock.h"

namespace pipc
{
namespace rte
{
namespace mock
{
class Mock_IApp : public IApp
{
public:
    MOCK_METHOD0(getProviderId, const session::ProviderId&());
    MOCK_CONST_METHOD0(getPort, transport::Port());
    MOCK_CONST_METHOD0(getSegmentSize, size_t());
    MOCK_METHOD0(isProvider, bool());
    MOCK_METHOD1(init, void(bool));
    MOCK_METHOD2(init, void(network::Socket&, transport::Port));
    MOCK_METHOD2(onProviderOnline, void(network::Socket&, transport::Port));
    MOCK_METHOD0(onProviderOffline, void());
    MOCK_METHOD1(onSocketOffline, void(network::Socket&));
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif
