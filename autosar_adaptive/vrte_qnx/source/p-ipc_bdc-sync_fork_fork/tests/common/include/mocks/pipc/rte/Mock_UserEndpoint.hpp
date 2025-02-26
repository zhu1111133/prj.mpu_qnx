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

#ifndef PIPC_RTE_MOCK_MOCK_USER_ENDPOINT_HPP
#define PIPC_RTE_MOCK_MOCK_USER_ENDPOINT_HPP

#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "mocks/pipc/protocol/Mock_PtpEndpoint.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/session/UserPtpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

namespace pipc
{
namespace rte
{
namespace mock
{
// TODO: Not sure if it makes more sense to insert mock layers or the real ones
template<typename TAppLayer = protocol::DefaultLayer>
class Mock_UserEndpoint : public protocol::mock::Mock_PtpEndpoint<protocol::mock::Mock_DefaultLayer,
                                                                  protocol::mock::Mock_DefaultLayer,
                                                                  protocol::mock::Mock_DefaultLayer,
                                                                  TAppLayer>
{
public:
    using NetworkLayer   = protocol::mock::Mock_DefaultLayer;
    using TransportLayer = protocol::mock::Mock_DefaultLayer;
    using SessionLayer   = protocol::mock::Mock_DefaultLayer;
    using AppLayer       = TAppLayer;
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_MOCK_MOCK_USER_ENDPOINT_HPP
