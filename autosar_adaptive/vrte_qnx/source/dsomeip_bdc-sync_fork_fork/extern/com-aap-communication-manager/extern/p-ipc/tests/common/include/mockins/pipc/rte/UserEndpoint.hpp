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

#ifndef PIPC_RTE_USERENDPOINT_HPP
#define PIPC_RTE_USERENDPOINT_HPP

#include "mocks/pipc/session/Mock_UserEndpoint.hpp"

namespace pipc
{
namespace session
{
inline namespace mockin
{
template<typename TAppLayer = protocol::DefaultLayer>
using Stub_UserEndpoint = mock::Mock_UserEndpoint<TAppLayer>;
} // namespace mockin

template<typename TAppLayer = protocol::DefaultLayer>
using UserEndpoint = mockin::Stub_UserEndpoint<TAppLayer>;

} // namespace session
} // namespace pipc

#endif // PIPC_RTE_USERENDPOINT_HPP
