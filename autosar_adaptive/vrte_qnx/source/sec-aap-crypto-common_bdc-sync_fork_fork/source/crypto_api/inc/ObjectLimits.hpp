// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_INC_OBJECT_LIMITS_HPP
#define CRYPTO_API_INC_OBJECT_LIMITS_HPP

#include <cstddef>

namespace ara
{
namespace crypto
{
/// Number of ara::crypto::cryp::CryptoProvider objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kCryptoProvidersCount{10U};

/// Number of ara::crypto::cryp::CryptoContext objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kCryptoContextsCount{20U};

/// Number of ara::crypto::cryp::CryptoObject objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kCryptoObjectsCount{10U};

/// Number of ara::crypto::IOInterface objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kIOInterfaceCount{20U};

/// Number of ara::crypto::VolatileTrustedContainer objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kVolatileTrustedContainerCount{10U};

/// Number of ara::crypto::keys::KeyStorageProvider objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kKeyStorageProvidersCount{10U};

/// Number of x509 objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kCryptoX509ImplCount{20U};

/// Number of ara::crypto::keys::KeySlot objects that can be created
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kKeySlotsCount{10U};

/// Number of IpcConnection objects that can be created which is the total number of the above
/// crypto objects
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Used by ObjectAllocator, see #49860
constexpr size_t kIpcConnectionsCount{kCryptoProvidersCount + kCryptoContextsCount +
                                      kCryptoObjectsCount + kIOInterfaceCount +
                                      kVolatileTrustedContainerCount + kKeyStorageProvidersCount +
                                      kCryptoX509ImplCount + kKeySlotsCount};

} // namespace crypto
} // namespace ara

#endif
