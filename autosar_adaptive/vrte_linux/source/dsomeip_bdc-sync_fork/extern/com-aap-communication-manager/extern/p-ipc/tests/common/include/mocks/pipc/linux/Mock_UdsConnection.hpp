/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_MOCK_MOCK_UDSCONNECTION_HPP
#define PIPC_LINUX_MOCK_MOCK_UDSCONNECTION_HPP

#include "Mock_Socket.hpp"
#include "pipc/ReturnCode.hpp"

namespace pipc
{
namespace lnx
{
/**
 * @brief Uds Peer Credentials structure
 */
struct UdsPeerCredentials
{
    pid_t pid; /* PID of sending process.  */
    uid_t uid; /* UID of sending process.  */
    gid_t gid; /* GID of sending process.  */
};

namespace mock
{
class Mock_UdsConnection;

class Mock_UdsConnection : public Mock_Socket
{
public:
    template<typename... TArgs>
    Mock_UdsConnection(TArgs&&...)
    {
        if (CtorHook)
        {
            CtorHook(*this);
        }
    }

    MOCK_METHOD1(connect, ReturnCode(const char*));
    MOCK_METHOD1(connect, ReturnCode(int));
    MOCK_METHOD2(send, ReturnCode(const void*, const size_t));

    template<typename T>
    ReturnCode send(const T& msg)
    {
        return send(reinterpret_cast<const void*>(&msg), sizeof(T));
    }

    MOCK_METHOD1(getPeerCredentials, ReturnCode(UdsPeerCredentials));

    static std::function<void(Mock_UdsConnection&)> CtorHook;
};

} // namespace mock
} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_MOCK_MOCK_UDSCONNECTION_HPP
