/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef _CRYPTO_API_IPC_INC_IPCERRORCODE_HPP_
#define _CRYPTO_API_IPC_INC_IPCERRORCODE_HPP_

#include <cstdint>

namespace ara
{
namespace crypto
{
namespace ipc
{

enum class IPCReturnCode : uint16_t
{
    NO_ERROR = 0x00,
    DAEMON_SHM_ERROR,
    DAEMON_UNKNOWN_REQ,
    DAEMON_REQ_FAILED,
    SERVER_CONN_INIT_FAILED,
    ERROR_CODE_MAX
};

constexpr const char* IPCReturnCodeMessage(IPCReturnCode v)
{
    switch (v)
    {
    case IPCReturnCode::NO_ERROR:
        return "ipc: no error";
    case IPCReturnCode::DAEMON_SHM_ERROR:
        return "ipc: shm error";
    case IPCReturnCode::DAEMON_UNKNOWN_REQ:
        return "ipc: unknwon request";
    case IPCReturnCode::DAEMON_REQ_FAILED:
        return "ipc: requrest failed";
    case IPCReturnCode::SERVER_CONN_INIT_FAILED:
        return "ipc: server connection init failed";
    default:
        return "ipc: unknown code";
    }
}

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
