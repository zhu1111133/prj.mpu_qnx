/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_MOCK_MOCK_SOCKET_HPP
#define PIPC_LINUX_MOCK_MOCK_SOCKET_HPP

#include <gmock/gmock.h>

namespace pipc
{
namespace lnx
{
namespace mock
{
class Mock_Socket
{
public:
    MOCK_METHOD0(close, void());
    MOCK_CONST_METHOD0(getFileDescriptor, int());
    MOCK_METHOD3(recv, bool(void*, const size_t, size_t&));

    template<typename T>
    bool recv(T& msg)
    {
        size_t amountRead = 0;
        return recv(reinterpret_cast<void*>(&msg), sizeof(T), amountRead);
    }
};

} // namespace mock
} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_MOCK_MOCK_SOCKET_HPP
