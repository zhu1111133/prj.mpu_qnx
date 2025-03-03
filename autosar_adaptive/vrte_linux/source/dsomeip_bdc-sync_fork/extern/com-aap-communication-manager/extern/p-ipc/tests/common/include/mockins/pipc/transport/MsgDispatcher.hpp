/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_TRANSPORT_MSGDISPATCHER_HPP
#define PIPC_TRANSPORT_MSGDISPATCHER_HPP

#include "mocks/pipc/transport/Mock_MsgDispatcher.hpp"

namespace pipc
{
namespace transport
{
inline namespace mockin
{
using MsgDispatcher = mock::Mock_MsgDispatcher;

}
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MSGDISPATCHER_HPP
