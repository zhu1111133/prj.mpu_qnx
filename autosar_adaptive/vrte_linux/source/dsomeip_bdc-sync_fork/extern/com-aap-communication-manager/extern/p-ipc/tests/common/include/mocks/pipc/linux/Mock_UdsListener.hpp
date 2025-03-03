/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_MOCK_MOCK_UDSLISTENER_HPP
#define PIPC_LINUX_MOCK_MOCK_UDSLISTENER_HPP

#include "Mock_Socket.hpp"

namespace pipc
{
namespace lnx
{
namespace mock
{
class Mock_UdsListener : public Mock_Socket
{
public:
    MOCK_METHOD2(createSocket, bool(const char*, mode_t));
    MOCK_METHOD0(acceptClient, int());
};

} // namespace mock
} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_MOCK_MOCK_UDSLISTENER_HPP
