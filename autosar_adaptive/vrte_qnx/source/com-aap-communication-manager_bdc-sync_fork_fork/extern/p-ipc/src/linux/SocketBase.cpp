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

#include "pipc/linux/SocketBase.hpp"

#include "pipc/logger/Logger.hpp"
#include "pipc/psx/Psx.hpp"

#include <cstring>

namespace pipc
{
namespace lnx
{
void SocketBase::close()
{
    if (m_socketFd != -1)
    {
        shutdown();
        psx::close(m_socketFd);
        m_socketFd = -1;
    }
}
// clang-format off
/* RULECHECKER_comment(2, 1, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
// clang-format on
void SocketBase::shutdown()
{
    psx::shutdown(m_socketFd, SHUT_RDWR);
}
// clang-format off
/* RULECHECKER_comment(2, 1, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
// clang-format on
bool SocketBase::recv(void* buf, const size_t bufSize, size_t& amountRead)
{
    if (m_socketFd == -1)
    {
        return false;
    }

    bool ret = false;
    do
    {
        ssize_t rc = psx::recv(m_socketFd, buf, bufSize, 0);
        if (rc > 0)
        {
            amountRead = static_cast<size_t>(rc);
            ret        = true;
            break;
        }

        if (rc == 0)
        {
            // LOG_INFO("service closed the SocketBase");
            ret = false;
            break;
        }

        if (rc == -1)
        {
            int recvErrno = psx::get_errno();
            if (recvErrno == EINTR)
            {
                continue;
            }
            else
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "recv returned errno: " << strerror(recvErrno);
                // clang-format on
                ret = false;
                break;
            }
        }
    } while (true);
    return ret;
}

} // namespace lnx
} // namespace pipc
