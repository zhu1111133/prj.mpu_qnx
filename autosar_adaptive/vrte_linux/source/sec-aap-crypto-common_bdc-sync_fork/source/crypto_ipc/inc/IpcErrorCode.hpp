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
    DAEMON_INIT_FAILED,
    ERROR_CODE_MAX
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
