/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
