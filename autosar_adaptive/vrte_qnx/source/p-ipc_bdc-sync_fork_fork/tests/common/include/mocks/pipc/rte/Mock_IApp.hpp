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
    MOCK_CONST_METHOD0(isGrantDenied, bool());
    MOCK_METHOD0(setGrantDenied, void());
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif
