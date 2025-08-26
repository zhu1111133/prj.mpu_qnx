/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_TRANSPORT_MESSAGE_HPP
#define PIPC_TRANSPORT_MESSAGE_HPP

#include "mocks/pipc/transport/Mock_Message.hpp"

namespace pipc
{
namespace transport
{
template<typename T>
using Datagram = mock::Mock_Datagram<T>;

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MESSAGE_HPP
