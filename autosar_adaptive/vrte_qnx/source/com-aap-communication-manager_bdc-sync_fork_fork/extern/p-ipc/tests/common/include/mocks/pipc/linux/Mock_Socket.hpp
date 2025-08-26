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
    MOCK_METHOD0(shutdown, void());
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
