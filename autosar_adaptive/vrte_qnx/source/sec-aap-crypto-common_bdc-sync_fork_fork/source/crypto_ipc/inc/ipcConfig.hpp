/// @copyright 2021 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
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

/// Maximum size of the shared memory buffers, in bytes
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in IpcCommonTypes.hpp - PWI #49860
// coverity[autosar_cpp14_a4_7_1_violation] Cannot lead to data loss
constexpr std::size_t MAX_SHM_SIZE{1U * 1024U * 1024U}; // 1MB

/// Default timeout used for IPC communication, in milliseconds
constexpr uint32_t kDefaultTimeout{10000U};

/// Special timeout for CryptoProvider requests to account for RSA key generation
// coverity[autosar_cpp14_m3_4_1_violation] Kept here along with all IPC consts
constexpr uint32_t kCryptoProviderTimeout{kDefaultTimeout * 3U};

#ifdef QNX
constexpr char const* kCryptoServiceChannel{"crypto_daemon"};
#else
// clang-format off
// RULECHECKER_comment(4, 1, check_c_style_array, "this is strncpy'd to sockaddr_un.sun_path and it must be a C array so that a static_assert can be used to avoid overflow at compile time", true)
// clang-format on
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in ConnectionClient.cpp - PWI #49860
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] identifier is unique - PWI #63937
// coverity[autosar_cpp14_m3_4_1_violation] Kept here along with all IPC consts
const char kCryptoServiceSocket[]{"/tmp/crypto_service_socket"};
#endif

// clang-format off
// RULECHECKER_comment(4, 1, check_c_style_array, "must be a C array so that a static_assert can be used to avoid overflow at compile time", true)
// clang-format on
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in Shm.cpp - PWI #49860
// coverity[autosar_cpp14_m3_4_1_violation] -> Because of better readability and maintenance.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] identifier is unique - PWI #63937
const char kCryptoServiceShmPrefix[]{"/crypto_service_shm_"};

// ToDo : the hardcoded values should be referenced from underlying Lib
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in IpcCommonTypes.hpp - PWI #49860
constexpr std::size_t kMaxSerialSize{32U};
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in IpcCommonTypes.hpp - PWI #49860
constexpr std::size_t kMaxKeyIdSize{20U};
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in IpcCommonTypes.hpp - PWI #49860
constexpr std::size_t kMaxNameSize{300U};

// RSA publickey of 4096 bits with a conventional e of 65537 is a total length of 526 octets
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in IpcCommonTypes.hpp - PWI #49860
constexpr std::size_t kMaxRawKeySize{526U};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif //_IPCCONFIG_HPP_
