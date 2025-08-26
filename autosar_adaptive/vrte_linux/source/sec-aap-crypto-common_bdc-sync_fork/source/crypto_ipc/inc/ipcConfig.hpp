/// @file      ipcConfig.hpp
/// @brief     Configurable parameters for IPC are defined in this header

#ifndef _IPCCONFIG_HPP_
#define _IPCCONFIG_HPP_

#include <cstddef>
#include <cstdint>

#include "ara/core/string_view.h"

namespace ara
{
namespace crypto
{
namespace ipc
{

constexpr std::size_t MAX_SHM_SIZE{1U * 1024U * 1024U}; // 1MB

#ifdef QNX
constexpr char const* kCryptoServiceChannel{"crypto_daemon"};
#else
// clang-format off
// RULECHECKER_comment(2, 1, check_c_style_array, "this is strncpy'd to sockaddr_un.sun_path and it must be a C array so that a static_assert can be used to avoid overflow at compile time", false)
// clang-format on
const char kCryptoServiceSocket[]{"/tmp/crypto_service_socket"};
#endif

constexpr char const* kCryptoServiceShmPrefix{"/crypto_service_shm_"};

// ToDo : the hardcoded values should be referenced from underlying Lib
constexpr std::size_t kMaxSerialSize = 32U;
constexpr std::size_t kMaxKeyIdSize = 20U;
constexpr std::size_t kMaxNameSize = 300U;

// RSA publickey of 4096 bits with a conventional e of 65537 is a total length of 526 octets
constexpr std::size_t kMaxRawKeySize = 526U;

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif //_IPCCONFIG_HPP_
